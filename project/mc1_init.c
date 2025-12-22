// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file mc1_init.c
 *
 * @brief This module initializes data structure holding motor control
 * parameters required to run motor 1 using field oriented control.
 * In this application to initialize variable required to run the application.
 *
 * Component: APPLICATION (Motor Control 1 - mc1)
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
#include <string.h>

#include "mc1_init.h"
#include "measure.h"
#include "foc.h"
#include "board_service.h"
#include "motion_control.h"
#include "util.h"
#include "mc1_user_params.h"
#include "mc1_calc_params.h"
#include "api.h"
#include "braking.h"

// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="STATIC FUNCTIONS ">

static void MCAPP_MC1ControlSchemeConfig(MC1APP_DATA_T *);
static void MCAPP_MC1LoadConfig(MC1APP_DATA_T *);
static void MCAPP_MC1FeedbackConfig(MC1APP_DATA_T *);
static void MCAPP_MC1LoadStartTransition(MCAPP_CONTROL_SCHEME_T *, 
                                            MCAPP_LOAD_T *);
static void MCAPP_MC1LoadStopTransition(MCAPP_CONTROL_SCHEME_T *, 
                                            MCAPP_LOAD_T *);
static void MCAPP_MC1OutputConfig(MC1APP_DATA_T *);
static void MCAPP_MC1APIConfig(MC1APP_DATA_T *);

// </editor-fold>

/**
* <B> Function: MCAPP_MC1ParamsInit (MC1APP_DATA_T *)  </B>
*
* @brief Function to reset variables used for current offset measurement.
*
* @param Pointer to the Application data structure required for 
* controlling motor 1.
* @return none.
* @example
* <CODE> MCAPP_MC1ParamsInit(&mc1); </CODE>
*
*/
void MCAPP_MC1ParamsInit(MC1APP_DATA_T *pMCData)
{    
    /* Reset all variables in the data structure to '0' */
    memset(pMCData,0,sizeof(MC1APP_DATA_T));

    pMCData->pControlScheme = &pMCData->controlScheme;
    pMCData->pMotorInputs = &pMCData->motorInputs;
    pMCData->pLoad = &pMCData->load;
    pMCData->pMotor = &pMCData->motor;
    pMCData->pPWMDuty = &pMCData->PWMDuty;
    
    /* Configure Feedbacks */
    MCAPP_MC1FeedbackConfig(pMCData);
    
    /* Configure Control Scheme */
    MCAPP_MC1ControlSchemeConfig(pMCData);
    
    /* Configure Load */
    MCAPP_MC1LoadConfig(pMCData);
    
    /* Configure Outputs */
    MCAPP_MC1OutputConfig(pMCData);
    
    /* Configure API data */
    MCAPP_MC1APIConfig(pMCData);

    /* Set motor control state as 'MTR_INIT' */
    pMCData->appState = MCAPP_INIT;
}

void MCAPP_MC1FeedbackConfig(MC1APP_DATA_T *pMCData)
{
    pMCData->HAL_MotorInputsRead = HAL_MC1MotorInputsRead;
}

void MCAPP_MC1ControlSchemeConfig(MC1APP_DATA_T *pMCData)
{
    MCAPP_CONTROL_SCHEME_T *pControlScheme;
    MCAPP_MEASURE_T *pMotorInputs;
    MCAPP_MOTOR_T *pMotor; 
    
    pControlScheme = pMCData->pControlScheme;
    pMotorInputs = pMCData->pMotorInputs;
    pMotor = pMCData->pMotor;
    
    /* Configure Inputs */  
    pControlScheme->pIa = &pMotorInputs->measureCurrent.Ia_actual;
    pControlScheme->pIb = &pMotorInputs->measureCurrent.Ib_actual;
    pControlScheme->pIc = &pMotorInputs->measureCurrent.Ic_actual;

    pControlScheme->pVdc = &pMotorInputs->measureVdc.value;  
    pControlScheme->pMotor = pMCData->pMotor;
    
    /* Initialize Motor parameters */
    pMotor->polePairs       = POLE_PAIRS;
    pMotor->Rs              = MOTOR_PER_PHASE_RESISTANCE;
    pMotor->Ls              = MOTOR_PER_PHASE_INDUCTANCE;
    pMotor->Ld              = MOTOR_PER_PHASE_INDUCTANCE;
    pMotor->Lq              = MOTOR_PER_PHASE_INDUCTANCE;
    pMotor->Ke              = MOTOR_BEMF_CONSTANT_ELEC;
    pMotor->KT              = MOTOR_TORQUE_CONSTANT;
    pMotor->J               = MOTOR_SHAFT_INERTIA;
    pMotor->NominalSpeed    = NOMINAL_SPEED_RPM;
    pMotor->MaxSpeed        = MAXIMUM_SPEED_RPM;
    pMotor->MinSpeed        = MINIMUM_SPEED_RPM;
    pMotor->RatedCurrent    = NOMINAL_CURRENT_PEAK; 

    /* Initialize FOC control parameters */
    if(CONTROL_MODE == 2)
    {
        pControlScheme->controlMode = SPEED_CONTROL_MODE;
    }
    else 
    {
        pControlScheme->controlMode = POSITION_CONTROL_MODE;
    } 
            
    pControlScheme->ctrlParam.lockTimeLimit = LOCK_TIME_COUNTS;
    pControlScheme->ctrlParam.lockVoltage = LOCKING_VOLTAGE;
    
    pControlScheme->ctrlParam.MaxVoltageSquare = MAX_VOLTAGE_SQUARE;
    
    /* Initialize fault parameters */
    pMCData->fault.overCurrentFaultLimit = OC_FAULT_LIMIT_PHASE;
    pMCData->fault.overVoltageFaultLimit = OVER_VOLATGE_FAULT_LIMIT;
    
    /* Initialize PI controller used for D axis current control */      
    pControlScheme->piId.param.kp = D_CURRCNTR_PTERM;       
    pControlScheme->piId.param.ki = D_CURRCNTR_ITERM;                 
    pControlScheme->piId.param.outMax = D_CURRCNTR_OUTMAX;
    pControlScheme->piId.param.outMin = -D_CURRCNTR_OUTMAX;
    pControlScheme->piId.stateVar.integrator = 0;
    pControlScheme->piId.stateVar.satState = 0;
    
    /* Initialize PI controller used for Q axis current control */   
    pControlScheme->piIq.param.kp = Q_CURRCNTR_PTERM;       
    pControlScheme->piIq.param.ki = Q_CURRCNTR_ITERM;                  
    pControlScheme->piIq.param.outMax = Q_CURRCNTR_OUTMAX;
    pControlScheme->piIq.param.outMin = -Q_CURRCNTR_OUTMAX;
    pControlScheme->piIq.stateVar.integrator = 0;
    pControlScheme->piIq.stateVar.satState = 0;

     /* Initialize speed PI controller  */   
    pControlScheme->piSpeed.param.kp = SPEEDCNTR_PTERM;       
    pControlScheme->piSpeed.param.ki = SPEEDCNTR_ITERM;           
    pControlScheme->piSpeed.param.outMax = SPEEDCNTR_OUTMAX;   
    pControlScheme->piSpeed.param.outMin = -SPEEDCNTR_OUTMAX;
    pControlScheme->piSpeed.stateVar.integrator = 0;
    pControlScheme->piSpeed.stateVar.satState = 0;
    
    /* Initialize Position PID controller  */   
    pControlScheme->pidPosition.param.kp = POSITION_PID_PTERM;     
    pControlScheme->pidPosition.param.ki = POSITION_PID_ITERM;
    pControlScheme->pidPosition.param.kd = POSITION_PID_DTERM;
    pControlScheme->pidPosition.param.wd = POSITION_PID_DFILTER_W;
    pControlScheme->pidPosition.param.Ts = MC1_LOOPTIME_SEC;
    pControlScheme->pidPosition.param.outMax = POSITION_PID_OUTMAX;   
    pControlScheme->pidPosition.param.outMin = -POSITION_PID_OUTMAX;
    pControlScheme->pidPosition.stateVar.filtDerivative = 0;
    pControlScheme->pidPosition.stateVar.prevError = 0;
    pControlScheme->pidPosition.stateVar.integrator = 0;
    pControlScheme->pidPosition.stateVar.satState = 0;
    
    /* Initialize Estimator Interface */
    pControlScheme->estimatorInterface.pTamagawaEnc = &pControlScheme->encoder;
    
    pControlScheme->encoder.pMotor = pMCData->pMotor;
    pControlScheme->encoder.encBitResolution = ENCODER_BIT_RESOLUTION;
    pControlScheme->encoder.CPR = ENCODER_CPR;
    pControlScheme->encoder.encoderID = ENCODER_ID;
    pControlScheme->encoder.homeOffsetCount = HOME_OFFSET_COUNTS;
    pControlScheme->encoder.tLoop.paramKp  = TL_KP;
    pControlScheme->encoder.tLoop.paramKi  = TL_KI_TS;
    pControlScheme->encoder.tLoop.peakSpeed = 2.5f*NOMINAL_SPEED_RPM;
    pControlScheme->encoder.tLoop.q30DeltaTs = DELTA_T_Q30;
    pControlScheme->encoder.speedFilterCoef = KFILTER_VELESTIM;
    if(ENCODER_OPERATION_MODE == 1)
    {
        pControlScheme->encoder.mode = SINGLE_TURN_ABSOLUTE;
    }
    else if(ENCODER_OPERATION_MODE == 2)
    {
        pControlScheme->encoder.mode = MULTI_TURN_ABSOLUTE;
    }
    else
    {
        pControlScheme->encoder.mode = RESET_ALL_ERRORS;
    }
    MCAPP_TamagawaEncoder_Config(&pControlScheme->encoder);
    

    /* Initialize position command parameters */
    pMCData->positionCmdDegree1 = START_POSITION;
    pMCData->positionCmdDegree2 = END_POSITION;
    
    /* Output Initializations */
    pControlScheme->pwmPeriod = (float)LOOPTIME_TCY; 
    pControlScheme->pPWMDuty = pMCData->pPWMDuty;
    
    /* Initialize application structure */
    pMCData->MCAPP_ControlSchemeInit = MCAPP_FOCInit;
    pMCData->MCAPP_ControlStateMachine = MCAPP_FOCStateMachine;
    
    pMCData->MCAPP_EncoderService = MCAPP_TamagawaEncoderService;
    
    pMCData->MCAPP_InputsInit = MCAPP_MeasureCurrentInit;
    pMCData->MCAPP_MeasureOffset = MCAPP_MeasureCurrentOffset;
    pMCData->MCAPP_GetProcessedInputs = MCAPP_MeasureCurrentCalibrate;
    pMCData->MCAPP_IsOffsetMeasurementComplete = 
                                       MCAPP_MeasureCurrentOffsetStatus;
    
}


void MCAPP_MC1LoadConfig(MC1APP_DATA_T *pMCData)
{  
    MCAPP_LOAD_T *pLoad; 
    MCAPP_CONTROL_SCHEME_T *pControlScheme;
    MCAPP_MEASURE_T *pMotorInputs;
    pLoad = pMCData->pLoad;
    pControlScheme = pMCData->pControlScheme;
    pMotorInputs = pMCData->pMotorInputs;
    
    /* Motion Profile parameters */
    pLoad->profileSelect = THIRD_ORDER_PROFILE;

    pLoad->sCurveProfile.maxAcceleration = SCURVE_PROFILE_MAX_ACCELERATION;
    pLoad->sCurveProfile.maxJerk    = SCURVE_PROFILE_MAX_JERK;
    pLoad->sCurveProfile.maxSpeed   = (float)(SCURVE_PROFILE_MAX_VELOCITY*M_PI/30.0f);
    pLoad->sCurveProfile.deltaT    = MC1_LOOPTIME_SEC;
    
    pLoad->secondProfile.maxAcceleration = TRAPEZOIDAL_PROFILE_MAX_ACCELERATION;
    pLoad->secondProfile.maxDeceleration = TRAPEZOIDAL_PROFILE_MAX_DECELERATION;
    pLoad->secondProfile.maxSpeed        = (float)(TRAPEZOIDAL_PROFILE_MAX_VELOCITY*M_PI/30.0f);
    pLoad->secondProfile.deltaT         = MC1_LOOPTIME_SEC;
    
    pLoad->rampProfile.maxSpeed = (float)(RAMP_PROFILE_MAX_VELOCITY*M_PI/30.0f);
    pLoad->rampProfile.deltaT  = MC1_LOOPTIME_SEC;
    
    pLoad->sRampProfile.maxSpeed = (float)(RAMP_PROFILE_MAX_VELOCITY*M_PI/30.0f);
    pLoad->sRampProfile.deltaT  = MC1_LOOPTIME_SEC;
    pLoad->sRampProfile.rampFilterConstant = K_SRAMP_FILTER;
    
    pLoad->maxTargetPosition = TARGET_POS_MAX;
    pLoad->minTargetPosition = TARGET_POS_MIN;
    pLoad->qeiCountToRad = (2*M_PI/ENCODER_CPR);
    pLoad->radToQeiCount = (ENCODER_CPR/(2*M_PI));
    
    pLoad->repeatDelay   = REPEAT_MOTION_DELAY;
    
    if(POSITION_COMMAND_MODE == 1)
    {
        pLoad->profileMode = PROFILE_MODE_REPEAT;
    }
    else if(POSITION_COMMAND_MODE == 0)
    {
        pLoad->profileMode = PROFILE_MODE_TRACKING;
    }    
    
    pLoad->brake.brakePWM_Period = AUX_PWM_LOOPTIME_TCY;
    MCAPP_BrakingInit(&pLoad->brake);
    pLoad->brake.pVdc = &pMotorInputs->measureVdc.value;
    pLoad->brake.pIqRef = &pControlScheme->ctrlParam.iqRef;
    pLoad->brake.pIdRef = &pControlScheme->ctrlParam.idRef;
    pLoad->brake.pVq = &pControlScheme->vdq.q;  
    pLoad->brake.pVd = &pControlScheme->vdq.d;   

    pLoad->pEstimatedPosition = &pControlScheme->encoder.positionCountOut;
    pLoad->pReferencePosition = &pControlScheme->ctrlParam.motionProfile_PosRef;
    pLoad->pSpeedFeedforward = &pControlScheme->ctrlParam.motionProfile_speedRef;  
    pLoad->pAccFeedforward = &pControlScheme->ctrlParam.motionProfile_accRef;
    pLoad->pFocState = &pControlScheme->focState;
    
	pMCData->MCAPP_LoadInit = MCAPP_MotionControlInit;
    pMCData->MCAPP_LoadStateMachine = MCAPP_MotionControlStateMachine;
    pMCData->MCAPP_IsLoadReadyToStart = MCAPP_IsLoadReadyToStart;
    pMCData->MCAPP_IsLoadReadyToStop = MCAPP_IsLoadReadyToStop;
    
    pMCData->MCAPP_LoadStartTransition = MCAPP_MC1LoadStartTransition;
    pMCData->MCAPP_LoadStopTransition = MCAPP_MC1LoadStopTransition;
}


void MCAPP_MC1APIConfig(MC1APP_DATA_T *pMCData)
{  
    MCAPP_InitializeAPIData();
}

void MCAPP_MC1LoadStartTransition(MCAPP_CONTROL_SCHEME_T *pControlScheme, 
                                    MCAPP_LOAD_T *pLoad)
{
    pControlScheme->focState = FOC_INIT; 
    pLoad->state = MOTION_CONTROL_WAIT;
    pLoad->stopCmd = 0;
}

/**
* <B> Function: MCAPP_MC1LoadStopTransition (MCAPP_CONTROL_SCHEME_T *,
*                                                        MCAPP_LOAD_T *)  </B>
*
* @brief Function to handle the load transition (running to stop)
*
* @param Pointer to the FOC control scheme data structure
* @param Pointer to the FOC Load parameter data structure
* #return none.
* 
* @example
* <CODE> MCAPP_MC1LoadStopTransition(pControlScheme, pLoad);  </CODE>
*
*/
void MCAPP_MC1LoadStopTransition(MCAPP_CONTROL_SCHEME_T *pControlScheme, 
                                    MCAPP_LOAD_T *pLoad)
{
    pLoad->state = MOTION_CONTROL_STOP;
}

void MCAPP_MC1OutputConfig(MC1APP_DATA_T *pMCData)
{
    pMCData->HAL_PWMSetDutyCycles = HAL_MC1PWMSetDutyCycles;
    pMCData->HAL_PWMEnableOutputs = HAL_MC1PWMEnableOutputs;
    pMCData->HAL_PWMDisableOutputs = HAL_MC1PWMDisableOutputs;
}