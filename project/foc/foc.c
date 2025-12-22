// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file foc.c
 *
 * @brief This module implements Field Oriented Control(FOC).
 *
 * Component: FOC
 *
 */
// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="Disclaimer ">

/*******************************************************************************
* SOFTWARE LICENSE AGREEMENT
* 
* © [2024] Microchip Technology Inc. and its subsidiaries
* 
* Subject to your compliance with these terms, you may use this Microchip 
* software and any derivatives exclusively with Microchip products. 
* You are responsible for complying with third party license terms applicable to
* your use of third party software (including open source software) that may 
* accompany this Microchip software.
* 
* Redistribution of this Microchip software in source or binary form is allowed 
* and must include the above terms of use and the following disclaimer with the
* distribution and accompanying materials.
* 
* SOFTWARE IS "AS IS." NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY,
* APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,
* MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT WILL 
* MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, INCIDENTAL OR 
* CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND WHATSOEVER RELATED TO
* THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS BEEN ADVISED OF THE 
* POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY
* LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL
* NOT EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR THIS
* SOFTWARE
*
* You agree that you are solely responsible for testing the code and
* determining its suitability.  Microchip has no obligation to modify, test,
* certify, or support the code.
*
*******************************************************************************/
// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <stdint.h>
#include <stdbool.h>

#include <math.h>

#include "foc.h"
#include "foc_types.h"

#include "clarke_park.h"
#include "svm.h"

#include "estim_interface.h"
#include "util.h"

// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="STATIC FUNCTIONS ">

static void MCAPP_FOCFeedbackPath(MCAPP_FOC_T *);
static void MCAPP_FOCForwardPath(MCAPP_FOC_T *);
static void MCAPP_CalculateModulationSiganl(MC_ABC_T *, MC_ABC_T *, float );

// </editor-fold>

// <editor-fold defaultstate="expanded" desc="Definitions ">

/* Define SPEED_LOOP_FEEDFORWARD to enable torque feed-forward in the speed loop
 *  for improved dynamic response. */
#undef SPEED_LOOP_FEEDFORWARD

/* Define CURRENT_LOOP_FEEDFORWARD to enable voltage feed-forward in the current 
 * loop for improved current tracking performance. */
#undef CURRENT_LOOP_FEEDFORWARD

// </editor-fold>

/**
* <B> Function: void MCAPP_FOCInit(MCAPP_FOC_T *)  </B>
*
* @brief Executes FOC Parameters Initialization.
*
* @param Pointer to the data structure containing FOC parameters.
* @return none.
* 
* @example
* <CODE> MCAPP_FOCInit(pControlScheme); </CODE>
*
*/
void MCAPP_FOCInit(MCAPP_FOC_T *pFOC)
{
    MCAPP_CONTROL_T *pCtrlParam = &pFOC->ctrlParam;
    
    /* Initialize PI state parameters */
    MC_ControllerPIReset(&pFOC->piId, 0);
    MC_ControllerPIReset(&pFOC->piIq, 0);
    MC_ControllerPIReset(&pFOC->piSpeed,0);
    MC_ControllerPIDReset(&pFOC->pidPosition,0);
    
    /* Initialize Estimator parameters */
    MCAPP_EstimatorInit(&pFOC->estimatorInterface); 
    
    pCtrlParam->lockTime = 0;
    pCtrlParam->speedRef = 0;
    pCtrlParam->idRef = 0;
    pCtrlParam->iqRef = 0;
    
    pFOC->faultStatus = 0;
    
    pFOC->pPWMDuty->dutycycle3 = 0;
    pFOC->pPWMDuty->dutycycle2 = 0;
    pFOC->pPWMDuty->dutycycle1 = 0;
}

/**
* <B> Function: void MCAPP_FOCStateMachine(MCAPP_FOC_T *)  </B>
*
* @brief Executes Position Speed and Current Control Loops and performs actions
*        associated with control state transition required for FOC.
*
* @param Pointer to the data structure containing FOC parameters.
* @return none.
* 
* @example
* <CODE> MCAPP_FOCStateMachine(&mc); </CODE>
*
*/
void MCAPP_FOCStateMachine(MCAPP_FOC_T *pFOC)
{

    MCAPP_CONTROL_T *pCtrlParam = &pFOC->ctrlParam;

    switch (pFOC->focState)
    {
        case FOC_INIT:
            MCAPP_FOCInit(pFOC); 
            
            pFOC->focState = FOC_WAIT;
            
            break;
            
        case FOC_WAIT:
            MCAPP_FOCFeedbackPath(pFOC);
            
			MCAPP_EstimatorStep(&pFOC->estimatorInterface); 
            
            if (pFOC->encoder.encReady == 1) 
            {
                pFOC->focState = FOC_CLOSE_LOOP;
            }

            break;
            
        case FOC_RTR_LOCK:
            MCAPP_FOCFeedbackPath(pFOC); 
            MCAPP_EstimatorStep(&pFOC->estimatorInterface); 
            pFOC->commutationAngle = 0;           
            
            /* Calculate sin and cos of theta (angle) */		
            pFOC->sincosTheta.sinx = sin(pFOC->commutationAngle);
            pFOC->sincosTheta.cosx = cos(pFOC->commutationAngle); 
            pFOC->vdq.d = pCtrlParam->lockVoltage;
            pFOC->vdq.q = 0;
            
            /* Perform inverse Clarke and Park transforms and generate phase voltages.*/
            MC_TransformParkInverse(&pFOC->vdq, &pFOC->sincosTheta, &pFOC->valphabeta);
            MC_TransformClarkeInverseSwappedInput(&pFOC->valphabeta, &pFOC->vabc); 
            MCAPP_CalculateModulationSiganl(&pFOC->vabc, &pFOC->vabcModulation, pFOC->vdc);
            
            /* Execute space vector modulation and generate PWM duty cycles */
            MC_CalculateSpaceVectorPhaseShifted(&pFOC->vabcModulation, 
                                            pFOC->pwmPeriod, pFOC->pPWMDuty);   
                
            if (pCtrlParam->lockTime < pCtrlParam->lockTimeLimit)
            {
                pCtrlParam->lockTime++;
            }
            else
            {
                pCtrlParam->lockTime = 0;
                pFOC->focState = FOC_CLOSE_LOOP;
                MC_ControllerPIReset(&pFOC->piId, 0);
                MC_ControllerPIReset(&pFOC->piIq, 0);
                
                /* Reset position counter
                 -------------------------*/
            }
            
            break;
          
        case FOC_CLOSE_LOOP:
            
            MCAPP_FOCFeedbackPath(pFOC);

            /* Estimate Speed and rotor position */
			MCAPP_EstimatorStep(&pFOC->estimatorInterface); 
           
            pFOC->commutationAngle  = pFOC->estimatorInterface.thetaEle.radian;
                        
            pCtrlParam->positionRef = pCtrlParam->motionProfile_PosRef;
            pCtrlParam->speedFeedforward = pCtrlParam->motionProfile_speedRef;    
 
            if(pFOC->controlMode == SPEED_CONTROL_MODE)
            {
                pCtrlParam->speedRef = pCtrlParam->targetSpeed; 
            }
            else
            {
                /* Execute Position Loop - Generate Speed Reference */
                /* The position reference and measured values are in QEI counts,
                   allowing the controller to operate on raw encoder resolution data */
                pFOC->pidPosition.inMeasure = pFOC->encoder.positionCountOut;          
                pFOC->pidPosition.inReference = pCtrlParam->positionRef;
                MC_ControllerPIDUpdate(&pFOC->pidPosition, pFOC->piSpeed.stateVar.satState);
                pCtrlParam->speedRef = pFOC->pidPosition.output + pCtrlParam->speedFeedforward; 
            }
 
            /* Execute Speed Loop - Generate Iq Reference */            
            pFOC->piSpeed.inMeasure = pFOC->estimatorInterface.speedMech.RPM;          
            pFOC->piSpeed.inReference = pCtrlParam->speedRef;
#ifdef SPEED_LOOP_FEEDFORWARD
            pFOC->piSpeed.feedForwardTerm = (pFOC->pMotor->J * pCtrlParam->motionProfile_accRef)/pFOC->pMotor->KT ;
#endif
            MC_ControllerPIUpdate(&pFOC->piSpeed, pFOC->piIq.stateVar.satState);
            pCtrlParam->iqRef = pFOC->piSpeed.output;      
            
            /* Generate Id Reference */
            pCtrlParam->idRef = 0 ;
                
            MCAPP_FOCForwardPath(pFOC);
            
            if(pFOC->encoder.encState == ENC_ERROR)
            {
                pFOC->focState = FOC_FAULT;
            }
            
            break;

        case FOC_FAULT:
            
            MCAPP_EstimatorStep(&pFOC->estimatorInterface);
            pFOC->faultStatus = 1;    
            
            break;
        
        default:
            pFOC->focState = FOC_FAULT;
            break;

    } /* End Of switch - case */
}

/**
* <B> Function: void MCAPP_FOCFeedbackPath (MCAPP_FOC_T *)  </B>
*
* @brief Function executing Clarke and Parks transforms for the feedback parameters
*
* @param Pointer to the data structure containing FOC parameters.
* @return none.
* 
* @example
* <CODE> MCAPP_FOCFeedbackPath(&mc); </CODE>
*
*/
static void MCAPP_FOCFeedbackPath(MCAPP_FOC_T *pFOC)
{
    pFOC->iabc.a = *(pFOC->pIa);
    pFOC->iabc.b = *(pFOC->pIb);
    pFOC->iabc.c = *(pFOC->pIc);
    pFOC->vdc    = *(pFOC->pVdc);
    
    /* Perform Clark & Park transforms to generate d axis and q axis currents */
    MC_TransformClarke(&pFOC->iabc, &pFOC->ialphabeta);
    MC_TransformPark(&pFOC->ialphabeta, &pFOC->sincosTheta, &pFOC->idq);
}

/**
* <B> Function: void MCAPP_FOCForwardPath(MCAPP_FOC_T *)  </B>
*
* @brief Executes Current Control loops, Inverse Transformations and SVM
*
* @param Pointer to the data structure containing FOC parameters.
* @return none.
* @example
* <CODE> MCAPP_FOCForwardPath(&mc); </CODE>
*
*/
static void MCAPP_FOCForwardPath(MCAPP_FOC_T *pFOC)
{    
    float vqSquaredLimit, vdSquared;
    
    /** Execute inner current control loops */
    /* Execute PI Control of D axis. */
    pFOC->piId.inMeasure = pFOC->idq.d;          
    pFOC->piId.inReference = pFOC->ctrlParam.idRef;
#ifdef CURRENT_LOOP_FEEDFORWARD
    float we = pFOC->ctrlParam.speedRef * RPM_TO_RAD_PER_SEC * pFOC->pMotor->polePairs;
    pFOC->piId.feedForwardTerm = -pFOC->pMotor->Lq * we * pFOC->ctrlParam.iqRef;
#endif
    MC_ControllerPIUpdate(&pFOC->piId, 0);
    pFOC->vdq.d = pFOC->piId.output ;         
    
    /* Generate Q axis current reference based on available voltage and D axis
       voltage */
    vdSquared  = pFOC->vdq.d * pFOC->vdq.d;
    vqSquaredLimit = pFOC->ctrlParam.MaxVoltageSquare - vdSquared;  

    pFOC->piIq.param.outMax = sqrt(vqSquaredLimit);
    pFOC->piIq.param.outMin = -(pFOC->piIq.param.outMax); 
    
    /* Execute PI Control of Q axis current. */  
    pFOC->piIq.inMeasure = pFOC->idq.q;          
    pFOC->piIq.inReference  = pFOC->ctrlParam.iqRef; 
#ifdef CURRENT_LOOP_FEEDFORWARD    
    pFOC->piIq.feedForwardTerm = we * pFOC->pMotor->Ke + pFOC->pMotor->Ld *we * pFOC->ctrlParam.idRef;
#endif    
    MC_ControllerPIUpdate(&pFOC->piIq, 0);
    pFOC->vdq.q = pFOC->piIq.output;
    
    /* Calculate sin and cos of theta (angle) */		
    pFOC->sincosTheta.sinx = sin(pFOC->commutationAngle);
    pFOC->sincosTheta.cosx = cos(pFOC->commutationAngle); 

    /* Perform inverse Clarke and Park transforms and generate phase voltages.*/
    MC_TransformParkInverse(&pFOC->vdq, &pFOC->sincosTheta, &pFOC->valphabeta);
    MC_TransformClarkeInverseSwappedInput(&pFOC->valphabeta, &pFOC->vabc);
  
    /* Calculate modulation signal input for SVM */
    MCAPP_CalculateModulationSiganl(&pFOC->vabc, &pFOC->vabcModulation, pFOC->vdc);

    /* Execute space vector modulation and generate PWM duty cycles */
    MC_CalculateSpaceVectorPhaseShifted(&pFOC->vabcModulation, pFOC->pwmPeriod, pFOC->pPWMDuty);
}


/**
* <B> Function: void MCAPP_CalculateModulationSiganl(MC_ABC_T *,MC_ABC_T *,float)  </B>
*
* @brief function for DC bus voltage compensation
*
* @param Pointer to the data structure containing phase voltage parameters input
* @param Pointer to the data structure containing phase voltage parameters output
* @param float variable for DC bus
* @return none.
* 
* @example
* <CODE>  MCAPP_CalculateModulationSiganl(&pFOC->vabc, &pFOC->vabcModulation, pFOC->vdc); </CODE>
*
*/
static void MCAPP_CalculateModulationSiganl(MC_ABC_T *pabcIn, MC_ABC_T *pvabcOut, float vdc)
{    
    pvabcOut->a = pabcIn->a*SQRT_3/vdc;
    pvabcOut->b = pabcIn->b*SQRT_3/vdc;
    pvabcOut->c = pabcIn->c*SQRT_3/vdc;
}


