// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file motion_control.h
 *
 * @brief This module contains the function declarations for the motion or load control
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


#ifndef MOTION_CONTROL_H
#define	MOTION_CONTROL_H

#ifdef	__cplusplus
extern "C" {
#endif

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include "motion_control_types.h"
    
// </editor-fold>


// <editor-fold defaultstate="collapsed" desc="DEFINITIONS ">   
    
#define MCAPP_LOAD_T                MCAPP_MOTION_CONTROL_T
    
// </editor-fold>
    
// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">

void MCAPP_MotionControlInit (MCAPP_LOAD_T *);
void MCAPP_MotionControlStateMachine (MCAPP_LOAD_T *);

void MCAPP_ResetProfile (MCAPP_MOTION_CONTROL_T *);

/**
* @brief Executes a jog motion between two defined positions.
*/
void MCAPP_ProfileJog (MCAPP_LOAD_T *, float, float);
/**
 * @brief Issues a point-to-point move command to a new target position.
 */
void MCAPP_ProfileMovetoCommand (MCAPP_MOTION_CONTROL_T *, float);
/**
 * @brief Issues a real-time tracking (follow) command for continuous position updates.
 */
void MCAPP_ProfileFollowCommand (MCAPP_MOTION_CONTROL_T *, float);

/**
 * @brief Initiates stopping of the motion profile. 
 */
inline static void MCAPP_ProfileStop (MCAPP_MOTION_CONTROL_T *pMotionControl)
{
    pMotionControl->stopCmd = 1;
}

int16_t MCAPP_IsLoadReadyToStart (MCAPP_LOAD_T *);
int16_t MCAPP_IsLoadReadyToStop (MCAPP_LOAD_T *);
    
// </editor-fold>

#ifdef	__cplusplus
}
#endif

#endif	/* MOTION_CONTROL_H */

