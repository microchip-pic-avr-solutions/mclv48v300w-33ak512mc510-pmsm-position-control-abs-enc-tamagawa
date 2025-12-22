// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file motion_profile_types.h
 *
 * @brief This header file lists data type definitions for Motion profile generation.
 *
 * Component: Motion Profile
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

#ifndef MOTION_PROFILE_TYPES_H
#define	MOTION_PROFILE_TYPES_H

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <stdint.h>
#include <stdbool.h>

// </editor-fold>

#ifdef	__cplusplus
extern "C" {
#endif

// <editor-fold defaultstate="collapsed" desc="ENUMERATED CONSTANTS ">

typedef enum
{
    RAMP_PROFILE_INIT = 0,
    RAMP_PROFILE_CONST_SPEED = 1,
    RAMP_PROFILE_COMPLETE = 2,
            
}MOTION_RAMP_STATE_T;

typedef enum
{
    SRAMP_PROFILE_INIT = 0,
    SRAMP_PROFILE_CONST_SPEED = 1,
    SRAMP_PROFILE_COMPLETE = 2,
            
}MOTION_SRAMP_STATE_T;
    
typedef enum
{
    SECOND_PROFILE_INIT = 0,
    SECOND_PROFILE_ACC = 1,
    SECOND_PROFILE_CONST_SPEED = 2,
    SECOND_PROFILE_DECC = 3,
    SECOND_PROFILE_COMPLETE = 4,
            
}MCAPP_TRAPEZOIDAL_STATE_T;

typedef enum
{
    SCURVE_INIT = 0,            // Initialization state: compute profile parameters
    SCURVE_JERK_UP_ACC = 1,     // Jerk limited ramp-up of acceleration [jerk > 0]
    SCURVE_CONST_ACC = 2,       // Constant acceleration phase [jerk = 0]
    SCURVE_JERK_DOWN_ACC = 3,   // Jerk limited ramp-down of acceleration [jerk < 0]
    SCURVE_CONST_SPEED = 4,     // Constant velocity phase
    SCURVE_JERK_DOWN_DEC = 5,   // Jerk limited ramp-down of deceleration [jerk < 0]
    SCURVE_CONST_DEC = 6,       // Constant deceleration phase [jerk = 0]
    SCURVE_JERK_UP_DEC = 7,     // Jerk limited ramp-up of deceleration [jerk > 0]
    SCURVE_COMPLETE = 8         // Final state: profile complete

} MCAPP_SCURVE_STATE_T;

// </editor-fold>


// <editor-fold defaultstate="collapsed" desc="VARIABLE TYPE DEFINITIONS ">

typedef struct
{
    uint8_t 
        state,              // Current state of the S-curve profile state machine
        complete,           // Flag indicating whether the profile generation is complete (1 = complete)
        trajectory,         // Selected trajectory type or mode (Type 1 to 6)
        stopRequest;        // Profile stop command
                        
    /* Input variables */
    float
        maxJerk,            // Maximum allowable jerk [rad/s^3]
        maxAcceleration,    // Maximum allowable acceleration/deceleration [rad/s^2]
        maxSpeed,           // Maximum allowable speed [rad/s]
        deltaT;             // Time step for profile update [sec]
    
    float
        thetaTargetInput,   // Input: Target position [rad]
        thetaInitInput;     // Input: Initial position [rad]
    
    /* Output variables */
    float
        omegaRef,           // Output: Velocity reference at current time [rad/s]
        thetaRefOut,        // Output: Final position after motion completion [rad]
        accRef;             // Output: Acceleration reference at current time [rad/s^2]
    
    /* Internal variables */
    float
        velAccM,            // Maximum velocity threshold for acceleration phase [rad/s]
        thetaAccM,          // Maximum position threshold acceleration phase [rad]
        thetaVelM,          // Maximum position threshold velocity phase[rad]
        thetaChange,        // Net change in position (target - initial) [rad]
        thetaInit,          // Initial position used internally [rad]
        jerk,               // Current jerk value [rad/s^3]
        acceleration,       // Current acceleration value [rad/s^2]
        thetaRefInt,        // Position reference at current time [rad]
        position,           // Internal: Position accumulator [rad]
        velocity,           // Internal: Velocity accumulator [rad/s]
        acc,                // Internal: Acceleration accumulator [rad/s^2]
        timeJerk,           // Time for jerk phase (ramp up/down of acceleration) [sec]
        timeVelocity,       // Time for constant velocity phase [sec]
        timeAccel,          // Time for total acceleration phase (includes t_j) [sec]
        timeAccumulator;    // Elapsed time in Accumulator [sec]
    
    float
        accDist,            // Acceleration distance
        sign;               // Direction sign

} MCAPP_SCURVE_PROFILE_T;


typedef struct
{
    uint8_t 
        state,              // Current state of the trapezoidal profile state machine
        complete;           // Flag indicating profile completion (1 = complete)

    /* Input variables */
    float
        maxAcceleration,    // Maximum allowable acceleration [rad/s^2]
        maxDeceleration,    // Maximum allowable deceleration [rad/s^2]
        maxSpeed,           // Maximum allowable speed [rad/s]
        deltaT;            // Time step for profile update [sec]
    
    float
        thetaTargetInput,   // Input: Target position [rad]
        thetaInitInput;     // Input: Initial position [rad]
    
    /* Output variables */
    float
        omegaRef,           // Output: Velocity reference at current time [rad/s]
        thetaRef;           // Output: Final position after motion completion [rad]
    
    /* Internal variables */    
    float
        maxThetaAcc,        // Maximum position threshold acceleration phase [rad]
        maxThetaDec,        // Maximum position threshold deceleration phase [rad]
        thetaAcc,           // Position change in acceleration phase [rad]
        thetaDec,           // Position change in deceleration phase [rad]
        thetaConstVelocity, // Maximum position threshold constant velocity phase [rad]
        thetaChange,        // Net angular displacement (target - initial) [rad]
        thetaInit,          // Initial position used internally [rad]
        acceleration,       // Current acceleration value [rad/s^2]
        deceleration,       // Current deceleration value [rad/s^2]
        sign;               // Direction sign
    
    float
        timeDec,             // Deceleration time
        timeAcc,             // Acceleration time
        timeAccumulator;     // Elapsed time in Accumulator [sec]

} MCAPP_TRAPEZOIDAL_PROFILE_T;


typedef struct
{
    float
        thetaTargetInput,   // Input: Target position [rad]
        thetaInitInput,     // Input: Initial position [rad]
        thetaRef,           // Output: Position reference at current time [rad]
        deltaT,            // Time step for position update [sec]
        maxSpeed;           // Maximum ramp speed [rad/s]

    uint8_t
        state,              // Current state of the ramp profile state machine
        complete;           // Flag indicating profile completion (1 = complete)

} MCAPP_RAMP_PROFILE_T;


typedef struct
{
    float
        thetaTargetInput,   // Input: Target position [rad]
        thetaInitInput,     // Input: Initial position [rad]
        rampTheta,           
        deltaT,             // Time step for position update [sec]
        maxSpeed,           // Maximum ramp speed [rad/s]
        rampFilterConstant, // Filter coefficient for ramp filter 
        thetaRef,           // Output: Position reference at current time [rad]
        thetaRefPrev,       // Previous theta
        omegaRef;           // Output: Velocity reference at current time [rad/s]

    uint8_t
        state,              // Current state of the ramp profile state machine
        complete;           // Flag indicating profile completion (1 = complete)

} MCAPP_SOFT_RAMP_PROFILE_T;

// </editor-fold>


#ifdef	__cplusplus
}
#endif

#endif	/* MOTION_PROFILE_TYPES_H */

