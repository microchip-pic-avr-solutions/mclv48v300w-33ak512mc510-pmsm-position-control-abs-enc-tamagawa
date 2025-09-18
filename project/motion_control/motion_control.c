// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file motion_control.c
 *
 * @brief This module implements motion/load control state machine.
 *
 * Component: LOAD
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

#include "motion_control.h"
#include "foc_types.h"
#include "board_service.h"
// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="Definitions ">
#define MAX_TRACKING_ERROR  1.0f /*  */
#define TRACKING_ERROR_RAMPRATE 0.1f
// </editor-fold>

/**
* <B> Function: void MCAPP_MotionControlInit (MCAPP_MOTION_CONTROL_T *)  </B>
*
* @brief Motion control initialization.
*
* @param Pointer to the data structure containing load parameters.
* @return none.
* @example
* <CODE> MCAPP_MotionControlInit(&genrLoad); </CODE>
*
*/
void MCAPP_MotionControlInit (MCAPP_MOTION_CONTROL_T *pMotionControl)
{
    pMotionControl->state = MOTION_CONTROL_WAIT;
}


/**
* <B> Function: void MCAPP_MotionControlStateMachine (MCAPP_MOTION_CONTROL_T *)  </B>
*
* @brief Motion control state machine.
*
* @param Pointer to the data structure containing load parameters.
* @return none.
* @example
* <CODE> MCAPP_MotionControlStateMachine(&load); </CODE>
*
*/

void MCAPP_MotionControlStateMachine (MCAPP_MOTION_CONTROL_T *pMotionControl)
{
    float estimatedPositionRadian;
    estimatedPositionRadian = (*(pMotionControl->pEstimatedPosition))* pMotionControl->qeiCountToRad;
    
    switch(pMotionControl->state)
    {
        case MOTION_CONTROL_WAIT:
            
            if(*(pMotionControl->pFocState) == FOC_CLOSE_LOOP)
            {

                MCAPP_ResetProfile(pMotionControl);
                pMotionControl->state = MOTION_CONTROL_RUN;

            }
            break;
            
            
        case MOTION_CONTROL_RUN:
             
            SaturateFloat(&pMotionControl->motionTargetPosition, 
                    pMotionControl->minTargetPosition, pMotionControl->maxTargetPosition);
            
            pMotionControl->positionCmdRadian = (pMotionControl->motionTargetPosition )*(DEGREE_TO_RADIAN) ;
           
            if(pMotionControl->profileMode == PROFILE_MODE_TRACKING)
            {
                float trackingError = estimatedPositionRadian - pMotionControl->positionCmdRadian; 
                if(fabs(trackingError) > MAX_TRACKING_ERROR)
                {
                    pMotionControl->trackingCmdOffset = trackingError;
                }
                RampToTarget(&pMotionControl->trackingCmdOffset, 0.0f, TRACKING_ERROR_RAMPRATE);
                
                *(pMotionControl->pReferencePosition) = (pMotionControl->positionCmdRadian 
                        + pMotionControl->trackingCmdOffset)* pMotionControl->radToQeiCount;
                *(pMotionControl->pSpeedFeedforward)  = 0;
            }
            else
            {
                switch(pMotionControl->profileSelect)
                {
                    case FLAT_PROFILE:

                        *(pMotionControl->pReferencePosition) 
                                = pMotionControl->positionCmdRadian * pMotionControl->radToQeiCount;
                        *(pMotionControl->pSpeedFeedforward)  = 0;

                        break;

                    case RAMP_PROFILE:
                        pMotionControl->rampProfile.thetaTargetInput = pMotionControl->positionCmdRadian;
                        pMotionControl->rampProfile.thetaInitInput = (estimatedPositionRadian);
                        MCAPP_RampProfileGenerate(&pMotionControl->rampProfile);
                        pMotionControl->profileComplete = pMotionControl->rampProfile.complete;
                        *(pMotionControl->pReferencePosition) 
                                = pMotionControl->rampProfile.thetaRef * pMotionControl->radToQeiCount;
                        *(pMotionControl->pSpeedFeedforward) = 0;

                        break;

                    case SECOND_ORDER_PROFILE:
                        pMotionControl->secondProfile.thetaTargetInput = pMotionControl->positionCmdRadian;
                        pMotionControl->secondProfile.thetaInitInput = (estimatedPositionRadian);
                        MCAPP_TrapezoidalProfileGenerate(&pMotionControl->secondProfile);
                        *(pMotionControl->pReferencePosition) 
                                = (pMotionControl->secondProfile.thetaRef)* pMotionControl->radToQeiCount ;
                        *(pMotionControl->pSpeedFeedforward) 
                                = pMotionControl->secondProfile.omegaRef * RAD_PER_SEC_TO_RPM;
                        pMotionControl->profileComplete = pMotionControl->secondProfile.complete;

                        break;

                    case THIRD_ORDER_PROFILE:
                        pMotionControl->sCurveProfile.thetaTargetInput = pMotionControl->positionCmdRadian;
                        pMotionControl->sCurveProfile.thetaInitInput = (estimatedPositionRadian);
                        MCAPP_SCurveProfileGenerate(&pMotionControl->sCurveProfile);
                        *(pMotionControl->pReferencePosition) 
                                = (pMotionControl->sCurveProfile.thetaRefOut) * pMotionControl->radToQeiCount;
                        *(pMotionControl->pSpeedFeedforward) 
                                = pMotionControl->sCurveProfile.omegaRef * RAD_PER_SEC_TO_RPM;
                        pMotionControl->profileComplete = pMotionControl->sCurveProfile.complete;
                        break;               
                }
            }     
            break;
            
        case MOTION_CONTROL_STOP:
            break;
            
        case MOTION_CONTROL_FAULT:            
            break;
            
        default:
            pMotionControl->state = MOTION_CONTROL_FAULT;
        break;
    }
    
#ifdef ENABLE_DYNAMIC_BRAKING    
    MCAPP_BrakePWM_Execute(&pMotionControl->brake);
#else
    HAL_BrakePWMDisableOutputs();
#endif
    
}

/**
* <B> Function: void MCAPP_IsLoadReadyToStart (MCAPP_MOTION_CONTROL_T *)  
* </B>
*
* @brief Load Ready to Start Interface Function.
*
* @param Pointer to the data structure containing load parameters.
* @return Ready to start Flag.
* @example
* <CODE> MCAPP_IsLoadReadyToStart(&genrLoad); </CODE>
*
*/
int16_t MCAPP_IsLoadReadyToStart (MCAPP_MOTION_CONTROL_T *pLoad)
{
    return 1;
}

/**
* <B> Function: void MCAPP_IsLoadReadyToStop (MCAPP_MOTION_CONTROL_T *)  
* </B>
*
* @brief Load Ready to Stop Interface Function.
*
* @param Pointer to the data structure containing load parameters.
* @return Ready to stop Flag.
* @example
* <CODE> MCAPP_IsLoadReadyToStop(&genrLoad); </CODE>
*
*/
int16_t MCAPP_IsLoadReadyToStop (MCAPP_MOTION_CONTROL_T *pLoad)
{
    return 1;
}

/**
* <B> Function: void MCAPP_ResetProfile (MCAPP_MOTION_CONTROL_T *)  
* </B>
*
* @brief Reset profile states.
*
* @param Pointer to the data structure containing load parameters.
* @return None.
* @example
* <CODE> MCAPP_ResetProfile(&genrLoad); </CODE>
*
*/
void MCAPP_ResetProfile (MCAPP_MOTION_CONTROL_T *pMotionControl)
{
    pMotionControl->rampProfile.state = RAMP_PROFILE_INIT;
    pMotionControl->secondProfile.state = SECOND_PROFILE_INIT;
    pMotionControl->sCurveProfile.state = SCURVE_INIT;
}

/**
* <B> Function: void MCAPP_ProfileJog (MCAPP_MOTION_CONTROL_T *, float, float)  
* </B>
*
* @brief Reset profile states.
*
* @param Pointer to the data structure containing load parameters.
* @param maximum target Position.
* @param minimum target Position.
* @return None.
* @example
* <CODE> MCAPP_ProfileJog(&genrLoad); </CODE>
*
*/
void MCAPP_ProfileJog (MCAPP_MOTION_CONTROL_T *pMotionControl, float minPosition, float maxPosition)
{
    
    if(pMotionControl->profileSelect == FLAT_PROFILE)
    {
        pMotionControl->jogCounter++;
        if(pMotionControl->jogCounter > pMotionControl->repeatDelay)
        {
            pMotionControl->jogCounter = 0;

            if(pMotionControl->jogSwap == 1)
            {
                pMotionControl->motionTargetPosition = minPosition;
                pMotionControl->jogSwap = 0;
            }
            else
            {
                pMotionControl->motionTargetPosition = maxPosition;
                pMotionControl->jogSwap = 1;
            }
        }
    }
    else
    {
        if(pMotionControl->profileComplete == 1 )
        {
            pMotionControl->jogCounter++;
            if(pMotionControl->jogCounter > pMotionControl->repeatDelay)
            {
                pMotionControl->jogCounter = 0;
                MCAPP_ResetProfile(pMotionControl);

                if(pMotionControl->jogSwap == 1)
                {
                    pMotionControl->motionTargetPosition = minPosition;
                    pMotionControl->jogSwap = 0;
                }
                else
                {
                    pMotionControl->motionTargetPosition = maxPosition;
                    pMotionControl->jogSwap = 1;
                }
            }
        } 
    }

}