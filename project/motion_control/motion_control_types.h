// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file motion_control_types.h
 *
 * @brief This module initializes data structure variable type definitions 
 * for the motion or load control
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

#ifndef MOTION_CONTROL_TYPES_H
#define	MOTION_CONTROL_TYPES_H

#ifdef	__cplusplus
extern "C" {
#endif

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">
#include <stdint.h>
#include <stdbool.h>
    
#include "motion_profile.h"
#include "motion_profile_types.h"
#include "braking.h"

// </editor-fold>
    
// <editor-fold defaultstate="expanded" desc="ENUMERATED CONSTANTS ">

typedef enum
{
    MOTION_CONTROL_WAIT = 1,        /* Initialize Run time parameters */
    MOTION_CONTROL_HOMING = 2,      /* Homing state */
    MOTION_CONTROL_RUN = 3,         /* Load is running */
    MOTION_CONTROL_STOP = 4,        /* Load is stopped */
    MOTION_CONTROL_FAULT = 5,       /* Motor is in Fault mode */

}MCAPP_MOTION_CONTROL_STATE_T;

/* Motion profile selection */
typedef enum
{
    
    FLAT_PROFILE = 1,              /* Flat Profile (Step Response) */
    RAMP_PROFILE = 2,              /* Ramp (1st Order) Profile */
    SECOND_ORDER_PROFILE = 3,      /* Trapezoidal (2nd Order) Profile */
    THIRD_ORDER_PROFILE = 4,       /* S-Curve (3rd Order) Profile (Jerk-Limited Motion) */

}MCAPP_MOTION_PROFILE_T;

/* Motion profile selection */
typedef enum
{
    PROFILE_MODE_SINGLE = 1,           /* Move to target once */
    PROFILE_MODE_REPEAT = 2,           /* Repeat motion mode */
    PROFILE_MODE_TRACKING = 3,         /* Continously follow the reference*/

}MCAPP_PROFILE_MODE_T;

// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="VARIABLE TYPE DEFINITIONS ">

typedef struct
{
    uint8_t
        state,              /* Current state of the motion control state machine */
        profileSelect,      /* Selected motion profile (e.g., S-curve, trapezoidal, ramp) */
        profileComplete,    /* Flag indicating completion of the current profile */
        profileMode,        /* Mode of profile (e.g., Repeat motion mode, Continously follow the reference) */
        stopCmd,            /* Motion stop command */
        jogSwap;            /* Flag for jog swap operation */
    
    uint32_t
        repeatDelay,        /* Delay between repeated motion profiles or cycles */
        jogCounter;         /* Counter for jog operations */
    
    MCAPP_SCURVE_PROFILE_T
        sCurveProfile;      /* S-curve motion profile structure */
    
    MCAPP_TRAPEZOIDAL_PROFILE_T
        secondProfile;      /* Trapezoidal motion profile structure */
    
    MCAPP_RAMP_PROFILE_T
        rampProfile;        /* Ramp motion profile structure */
    
    MCAPP_SOFT_RAMP_PROFILE_T
        sRampProfile;
    
    MC1APP_BRAKING_T
        brake;
    
    float
        positionCmdRadian,      /* Commanded target position in radians */
        motionTargetPosition,   /* Commanded target position in Degrees */
        qeiCountToRad,          /* Conversion factor from QEI counts to radians */
        radToQeiCount,          /* Conversion factor from radians to QEI counts */
        trackingCmdOffset,      /* Position command ramp offset (tracking mode) */
        maxTargetPosition,      /* Maximum allowed target position (limit) */
        minTargetPosition;      /* Minimum allowed target position (limit) */
    
    uint8_t
        *pFocState;             /* Pointer to FOC (Field Oriented Control) state variable */
    
    int32_t
        *pEstimatedPosition;    /* Pointer to estimated position variable */
        
    float
        *pReferencePosition,    /* Pointer to reference (commanded) position variable */
        *pSpeedFeedforward,     /* Pointer to speed feed-forward variable */
        *pAccFeedforward;       /* Pointer to acceleration feed-forward variable */
            
}MCAPP_MOTION_CONTROL_T;

// </editor-fold>


#ifdef	__cplusplus
}
#endif

#endif	/* MOTION_CONTROL_TYPES_H */

