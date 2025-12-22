// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file motion_profile.h
 *
 * @brief This header file lists interface functions 
 * for the Motion profile generation.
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

#ifndef MOTION_PROFILE_H
#define	MOTION_PROFILE_H

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <stdint.h>
#include <stdbool.h>
#include "motion_profile_types.h"

// </editor-fold>

#ifdef	__cplusplus
extern "C" {
#endif

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">
    
/**
* <B> Function: void MCAPP_SCurveProfileGenerate (MCAPP_SCURVE_PROFILE_T *) </B>
*
* @brief Generates a third-order S-curve motion profile for smooth position 
* control with limited jerk, acceleration, and velocity. Profile is generated 
* adhering to the values constraints defined by maxJerk [rad/s^3], 
* maxAcceleration [rad/s^2], and maxSpeed [rad/s].
*
* @param Pointer to the data structure containing S-Curve parameters.
* @return none.
* @example
* <CODE> MCAPP_SCurveProfileGenerate(&sCurveProfile); </CODE>
*
*/
void MCAPP_SCurveProfileGenerate(MCAPP_SCURVE_PROFILE_T *);

/**
* <B> Function: void MCAPP_TrapezoidalProfileGenerate (MCAPP_TRAPEZOIDAL_PROFILE_T *) </B>
*
* @brief Generates a trapezoidal motion profile based on the configured parameters.
*
* @param Pointer to the data structure containing Trapezoidal profile parameters :
* @return none.
* @example
* <CODE> MCAPP_TrapezoidalProfileGenerate(&profile); </CODE>
*
*/
void MCAPP_TrapezoidalProfileGenerate(MCAPP_TRAPEZOIDAL_PROFILE_T *);

/**
* <B> Function: void MCAPP_RampProfileGenerate (MCAPP_RAMP_PROFILE_T *) </B>
*
* @brief Generates a linear ramp motion profile based on specified maximum speed
* current and target positions.
*
* @param Pointer to the data structure containing ramp profile parameters
* @return none.
* @example
* <CODE> MCAPP_RampProfileGenerate(&rampProfile); </CODE>
*
*/
void MCAPP_RampProfileGenerate(MCAPP_RAMP_PROFILE_T *);

/**
* <B> Function: void MCAPP_SCurveProfileStop (MCAPP_SCURVE_PROFILE_T *) </B>
*
* @brief Resets internal state and triggers jerk-limited S-Curve stopping profile
*        to decelerate the motor to a controlled stop.
*
* @param Pointer to the data structure containing S-Curve parameters.
* @return none.
* @example
* <CODE> MCAPP_SCurveProfileStop(&sCurveProfile); </CODE>
*
*/
void MCAPP_SCurveProfileStop(MCAPP_SCURVE_PROFILE_T *);

/**
* <B> Function: void MCAPP_SoftRampProfileGenerate (MCAPP_SOFT_RAMP_PROFILE_T *) </B>
*
* @brief Generate ramp-filtered position profile for smooth command transitions
*
* @param Pointer to the data structure containing soft ramp profile parameters
* @return none.
* @example
* <CODE> MCAPP_SoftRampProfileGenerate(&srampProfile); </CODE>
*
*/
void MCAPP_SoftRampProfileGenerate(MCAPP_SOFT_RAMP_PROFILE_T *);

// </editor-fold>

#ifdef	__cplusplus
}
#endif

#endif	/* MOTION_PROFILE_H */

