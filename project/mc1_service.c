// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file mc1_service.c
 *
 * @brief This module implements motor control.
 *
 * Component: MOTOR CONTROL APPLICATION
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

#include <libq.h>
#include "diagnostics.h"
#include "board_service.h"
#include "mc1_init.h"
#include "mc1_service.h"
#include "foc_types.h"
#include "fault.h"
#include "api.h"
// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="Definitions ">
#define POT_FILTER_COEF 0.2f /* Filter coefficient for potentiometer */
// </editor-fold>

// <editor-fold defaultstate="expanded" desc="VARIABLES ">

MC1APP_DATA_T mc1;
MC1APP_DATA_T *pMC1Data = &mc1;

// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="STATIC FUNCTIONS ">

static void MC1APP_StateMachine(MC1APP_DATA_T *);
static void MCAPP_MC1ReceivedDataProcess(MC1APP_DATA_T *);

// </editor-fold>

/**
* <B> Function: void MC1APP_StateMachine (MC1APP_DATA_T *)  </B>
*
* @brief Application state machine.
*
* @param Pointer to the data structure containing Application parameters.
* @return none.
* 
* @example
* <CODE> MC1APP_StateMachine(&mc); </CODE>
*
*/
static void MC1APP_StateMachine(MC1APP_DATA_T *pMCData)
{
    MCAPP_MEASURE_T *pMotorInputs = pMCData->pMotorInputs;
    MCAPP_CONTROL_SCHEME_T *pControlScheme = pMCData->pControlScheme;
    MCAPP_LOAD_T *pLoad = pMCData->pLoad;
 
    MCAPP_MC1ReceivedDataProcess(pMCData);
    
    pMCData->MCAPP_EncoderService(&pControlScheme->encoder);
    
    switch(pMCData->appState)
    {
    case MCAPP_INIT:

        pMCData->HAL_PWMDisableOutputs();

        /* Stop the motor */
        pMCData->runCmd = 0;
        
        pMCData->MCAPP_ControlSchemeInit(pControlScheme);
        pMCData->MCAPP_InputsInit(pMotorInputs);
        pMCData->MCAPP_LoadInit(pLoad);       
        
        pMCData->appState = MCAPP_CMD_WAIT;

        break;
        
    case MCAPP_CMD_WAIT:
        if(pMCData->runCmd == 1)
        {
            pMCData->appState = MCAPP_OFFSET;
        }
       break;
       
    case MCAPP_OFFSET:

        /* Measure Initial Offsets */
        pMCData->MCAPP_MeasureOffset(pMotorInputs);

        if(pMCData->MCAPP_IsOffsetMeasurementComplete(pMotorInputs))
        {
            pMCData->appState = MCAPP_LOAD_START_READY_CHECK;
        }

        break;

    case MCAPP_LOAD_START_READY_CHECK:
        
        pMCData->MCAPP_GetProcessedInputs(pMotorInputs);
        pMCData->MCAPP_LoadStateMachine(pLoad);
        
        if(pMCData->MCAPP_IsLoadReadyToStart(pLoad))
        {
            /* Load is ready, start the motor */
            pMCData->HAL_PWMEnableOutputs();

            pMCData->MCAPP_LoadStartTransition(pControlScheme, pLoad); 

            pMCData->appState = MCAPP_RUN;
        }
        break;
            
    case MCAPP_RUN:
        
        /* Compensate motor current offsets */
        pMCData->MCAPP_GetProcessedInputs(pMotorInputs);
        /* Check for overcurrent and overvoltage faults */
        if (MCAPP_Fault_Detect(pMotorInputs, &pMCData->fault) == 1)
        {
            pMCData->appState = MCAPP_FAULT;
            break;
        } 

        pMCData->MCAPP_ControlStateMachine(pControlScheme);
        /* Check for control scheme faults */
        if(pControlScheme->faultStatus == 1) 
        {
            pMCData->appState = MCAPP_FAULT;
            break;
        }
        
        /* Execute load state machine */
        pMCData->MCAPP_LoadStateMachine(pLoad);

        if (pMCData->runCmd == 0)
        {
            /* Exit loop if motor not run */
            pMCData->appState = MCAPP_LOAD_STOP_READY_CHECK;
            pMCData->load.stopCmd = 1;
        }
        
        break;

    case MCAPP_LOAD_STOP_READY_CHECK:
        
        pMCData->MCAPP_LoadStateMachine(pLoad);
        
        /* Load is ready, stop the motor */
        pMCData->MCAPP_GetProcessedInputs(pMotorInputs);
        pMCData->MCAPP_ControlStateMachine(pControlScheme);
        
        if(pMCData->MCAPP_IsLoadReadyToStop(pLoad))
        {    
            pMCData->MCAPP_LoadStopTransition(pControlScheme, pLoad);
            pMCData->appState = MCAPP_STOP;
        }

        break;

    case MCAPP_STOP:
        pMCData->HAL_PWMDisableOutputs();
        pMCData->appState = MCAPP_INIT;
        
        break;
        
    case MCAPP_FAULT:
        pMCData->HAL_PWMDisableOutputs();
        break;
        
    default:
        pMCData->HAL_PWMDisableOutputs();
        break;     

    } /* end of switch-case */
    
    /* Fault Handler */
    if ((pControlScheme->faultStatus == 1)||(pMCData->appState == MCAPP_FAULT))
    {
        pMCData->HAL_PWMDisableOutputs();
    } 
}

/**
* <B> Function: MC1_ADC_INTERRUPT()  </B>
*
* @brief ADC interrupt vector ,and it performs following actions:
*        (1) Increments DiagnosticsStepIsr for X2C Scope 
*        (2) Reads motor 1 phase currents,bus current and phase voltage
*            feedbacks from ADC data buffers.
*        (3) Executes Field Oriented Control based on the current,voltage
*            feedbacks.
*        (4) Loads duty cycle values generated by FOC to the registers
*            of PWM Generators controlling motor 1.
* 
* @param none.
* @return none.
* 
* @example none
*
*/
void __attribute__((__interrupt__,no_auto_psv)) MC1_ADC_INTERRUPT()
{
    int16_t __attribute__((__unused__)) adcBuffer;
    
    #ifdef ENABLE_DIAGNOSTICS
        DiagnosticsStepIsr();
    #endif
         
    pMC1Data->HAL_MotorInputsRead(pMC1Data->pMotorInputs);
    
    MC1APP_StateMachine(pMC1Data);

    pMC1Data->HAL_PWMSetDutyCycles(pMC1Data->pPWMDuty);
        
    adcBuffer = MC1_ClearADCIF_ReadADCBUF();
    
	MC1_ClearADCIF();
}
/**
* <B> Function: _PWMInterrupt()     </B>
*
* @brief Function to handle PWM Fault Interrupt from Fault PCI
*        
* @param none.
* @return none.
* 
* @example none
* 
*/
void __attribute__((__interrupt__,no_auto_psv)) _PWMInterrupt()
{
    HAL_MC1ClearPWMPCIFault();
    mc1.appState = MCAPP_FAULT;
    mc1.fault.faultState = MCAPP_OVERCURRENT_FAULT_DCBUS;
    ClearPWMIF(); 
}

/**
* <B> Function: void MCAPP_MC1ServiceInit (void)  </B>
*
* @brief Function to initialize the MC1 parameters
*
* @param Pointer to the data structure containing Application parameters.
* @return none.
* 
* @example
* <CODE> MCAPP_MC1ServiceInit(); </CODE>
*
*/
void MCAPP_MC1ServiceInit(void)
{
    MCAPP_MC1ParamsInit(pMC1Data);

    MC1_ClearADCIF();
    MC1_EnableADCInterrupt();
    
    pMC1Data->HAL_PWMDisableOutputs();
}

/**
* <B> Function: void MCAPP_MC1InputBufferSet (int16_t)  </B>
*
* @brief Function store the run command and direction change command
*
* @param run command
* @return none.
* 
* @example
* <CODE> MCAPP_MC1InputBufferSet(runCmdMC1 ); </CODE>
*
*/
void MCAPP_MC1InputBufferSet(int16_t runCmd , int16_t profileModeChange)
{ 
    pMC1Data->runCmdBuffer = runCmd;  
    pMC1Data->profileModeCmdBuffer = profileModeChange;
}

/**
* <B> Function: void MCAPP_MC1ReceivedDataProcess (MC1APP_DATA_T *)  </B>
*
* @brief Function to process the received ADC and digital input data
*
* @param Pointer to the data structure containing Application parameters.
* @return none.
* 
* @example
* <CODE> MCAPP_MC1ReceivedDataProcess(&mc); </CODE>
*
*/
static void MCAPP_MC1ReceivedDataProcess(MC1APP_DATA_T *pMCData)
{
    MCAPP_CONTROL_SCHEME_T *pControlScheme = pMCData->pControlScheme;
    MCAPP_MOTOR_T *pMotor = pMCData->pMotor;
    MCAPP_MEASURE_T *pMotorInputs = pMCData->pMotorInputs;
    float potValueNormalized;
     
    pMCData->runCmd = pMCData->runCmdBuffer; 
    pMCData->profileModeCmd = pMCData->profileModeCmdBuffer;

    /* Apply low-pass filter to potentiometer input to reduce high frequency noise */
    LowPassFilter(pMotorInputs->measurePot, POT_FILTER_COEF, &pMotorInputs->measurePotFilt);
  
    potValueNormalized = ( pMotorInputs->measurePotFilt/(MAX_ADC_COUNT)) ; 
    
    pMCData->targetSpeed =  pMotor->MinSpeed + 
                ((pMotor->NominalSpeed - pMotor->MinSpeed) * potValueNormalized) ;
       
    pControlScheme->ctrlParam.targetSpeed = pMCData->targetSpeed;
    
    /* Update or interface motor control data with API data */
    MCAPP_InterfaceAPIData(pMCData);
    
    if(pMCData->load.profileMode == PROFILE_MODE_REPEAT)
    {   /* Target position alternates between startPosition and endPosition*/
        float startPosition = pMCData->positionCmdDegree1 ;
        float endPosition = pMCData->positionCmdDegree2 ;
        MCAPP_ProfileJog(&pMCData->load, startPosition, endPosition);
    }    
    else if(pMCData->load.profileMode == PROFILE_MODE_TRACKING)
    {   /*Target position follows the potentiometer input*/
        float targetPosition = pMCData->positionCmdDegree1 + 
                (pMCData->positionCmdDegree2 - pMCData->positionCmdDegree1) * potValueNormalized;
        MCAPP_ProfileFollowCommand(&pMCData->load, targetPosition);
    }
    else if(pMCData->load.profileMode == PROFILE_MODE_SINGLE)
    {
        MCAPP_ProfileMovetoCommand(&pMCData->load, pMCData->positionCmdDegree2);
    }

    pMotorInputs->measureVdc.value = pMotorInputs->measureVdc.count * MC1_PEAK_VOLTAGE/MAX_ADC_COUNT;
    
}


