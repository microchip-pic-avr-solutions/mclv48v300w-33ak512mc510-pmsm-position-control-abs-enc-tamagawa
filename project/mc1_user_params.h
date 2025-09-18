// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file mc1_user_params.h
 *
 * @brief This file has definitions to be configured by the user for spinning
 * 		  motor 1 using field oriented control.
 *
 * Component: APPLICATION (motor control 1 - mc1)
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

#ifndef __MC1_USER_PARAMS_H
#define __MC1_USER_PARAMS_H

#ifdef __cplusplus
extern "C" {
#endif

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <stdint.h>
#include <math.h>
#include "util.h"

// </editor-fold>

// <editor-fold defaultstate="expanded" desc="MACROS ">

/** Define macros for operational Modes */
/* Define INTERNAL_OPAMP_CONFIG to use internal op-amp outputs(default), 
 * Undefine INTERNAL_OPAMP_CONFIG to use external op-amp outputs from the 
   development board;Ensure the jumper resistors are modified on DIM  */
#define INTERNAL_OPAMP_CONFIG
     
/*Motor Selection : 1 = Leadshine 24V Servo Motor ELVM6020V24EH-M17-HD (200W)  */
#define MOTOR  1
    
// </editor-fold> 
    
// <editor-fold defaultstate="collapsed" desc="MOTOR SELECTION HEADER FILES ">
    
#if MOTOR == 1
    #include "motor_params_leadshine24EH_M17.h"
#else
    #include "motor_params_leadshine24EH_M17.h" 
#endif
// </editor-fold> 

// <editor-fold defaultstate="expanded" desc="DEFINITIONS ">
    
/** Select Control mode */    
/* CONTROL_MODE :   1 = Position control mode
                    2 = Speed control mode */    
#define CONTROL_MODE   1
  
/* Encoder operation mode selection:
 * 1 = SINGLE-TURN ABSOLUTE MODE: Single-turn absolute position measurement
 * 
 * 2 = MULTI-TURN MODE: Multi-turn position measurement (requires battery connection). 
 * On first use after connecting the battery, a Reset Error 
 * operation(ENCODER_OPERATION_MODE = 3)must be performed to clear the Battery Error flag.
 * 
 * 3 = RESET ALL ERROR OPERATION: Clears all error flags 
 *     (Set the ENCODER_OPERATION_MODE as 3 and press the start button for Reset operation)
 */
#define ENCODER_OPERATION_MODE   1 
    
/** Position Command mode : 0 = Tracking mode: Target position follows the 
                                potentiometer input
                            1 = Repeat mode: Target position alternates between 
                                START_POSITION and END_POSITION        */
#define POSITION_COMMAND_MODE   1
/* Start target position in degrees */ 
#define START_POSITION  0.0f
/* End target position in degrees */
#define END_POSITION    360.0f   

    
/** Select Motion Profile */    
/** Motion Profile Selection:    
 *      1 = Flat profile(Step-response) - used for PID tuning, aggressive response                        
 *      2 = Ramp(First-order) motion profile
 *      3 = Trapezoidal(Second-order) motion profile
 *      4 = S-Curve(Third-order) motion profile - jerk-limited motion        */
#define MOTION_PROFILE     4
    
/** Board Parameters */
/* Peak measurement voltage of the board (unit : volts)*/
#define MC1_PEAK_VOLTAGE                75.9   
/* Peak measurement current of the board (unit : amps)
   Peak Current  = Vref / (op-amp Gain * Rshunt) 
   where op-amp Gain = 24.95, Vref = 1.65V and Rshunt = 0.003ohm */
#define MC1_PEAK_CURRENT                22.0     
/* Nominal DC Bus Voltage required by the motor (unit : volts)*/ 
#define DC_LINK_VOLTAGE                 24.0f 
    
/**DC Bus Utilization Factor or Modulation Index Limit*/    
#define DCBUS_UTILIZATION_FACTOR        0.9f  


/******************************************************************************/
/******************************************************************************/
/* Motion Control Parameters */

/* S-curve curve profile parameters */
/* Maximum velocity limit (unit : RPM)*/
#define SCURVE_PROFILE_MAX_VELOCITY       400.0f
/* Maximum acceleration/deceleration limit (unit : rad/s^2)*/
#define SCURVE_PROFILE_MAX_ACCELERATION   2000.0f 
/* Maximum jerk limit (unit : rad/s^3)*/
#define SCURVE_PROFILE_MAX_JERK           10000.0f

/* Trapezoidal profile parameters */
/* Maximum velocity limit (unit : RPM)*/
#define TRAPEZOIDAL_PROFILE_MAX_VELOCITY       400.0f
/* Maximum acceleration limit (unit : rad/s^2)*/
#define TRAPEZOIDAL_PROFILE_MAX_ACCELERATION   2000.0f
/* Maximum deceleration limit (unit : rad/s^2)*/
#define TRAPEZOIDAL_PROFILE_MAX_DECELERATION   2000.0f   

/* Ramp profile parameters */
#define RAMP_PROFILE_MAX_VELOCITY     200.0f
    
/* Delay for repeat motion in seconds */  
#define REPEAT_MOTION_DELAY_SEC  0.4f
/******************************************************************************/
/* Home offset from zero position, in mechanical degrees */
#define HOME_OFFSET_DEGREES    0
/******************************************************************************/
#define TARGET_POS_MIN      -36000.0f    /* Maximum target position in degrees */
#define TARGET_POS_MAX      36000.0f     /* Minimum target position in degrees  */
    
/******************************************************************************/
/******************************************************************************/
/* Load Parameters */
/* Inertia of the external load (unit : kg m^2)*/
#define LOAD_INERTIA  0.0f    
    
/******************************************************************************/
/******************************************************************************/
/*Fault parameters*/ 
/* DC Bus Overvoltage fault limit(software) */
#define OVER_VOLATGE_FAULT_LIMIT        52.0f   
    
// </editor-fold>

#ifdef __cplusplus
}
#endif

#endif	/* end of __MC1_USER_PARAMS_H */
