// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file motor_params_leadshine24EH_M17.h
 *
 * @brief This file contains motor parameters, control parameters and other 
 * related user-configurable settings for operating the specified motor under 
 * position control using Field-Oriented Control (FOC).
 *
 * Motor : Leadshine 24V Servo Motor ELVM6020V24EH-M17-HD (24V 200W)
 * Servo motor with 17 bit absolute encoder, with brake.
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

#ifndef __MOTOR_PARAMS_LEADSHINE24_EH_M17_H
#define __MOTOR_PARAMS_LEADSHINE24_EH_M17_H

#ifdef __cplusplus
extern "C" {
#endif

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <math.h>
#include <stdint.h>

// </editor-fold>

// <editor-fold defaultstate="expanded" desc="DEFINITIONS/CONSTANTS ">
/******************************************************************************/    
/******************************************************************************/
/** Motor Parameters */   
/*Parameters of Leadshine 24V Servo Motor ELVM6020V24EH-M17-HD (24V 200W)*/
/* No.of pole pairs*/
#define POLE_PAIRS                                      5
/* per phase resistance (unit : ohm) */
#define MOTOR_PER_PHASE_RESISTANCE                      0.180f
/* per phase inductance (unit : henry) */
#define MOTOR_PER_PHASE_INDUCTANCE                      0.000330f
/* Motor Back EMF Constant (unit : line voltage peak / kRPM) */
#define MOTOR_BEMF_CONSTANT_MECH                        6.25f
/* Minimum speed of the motor (unit : RPM)*/
#define MINIMUM_SPEED_RPM                               0.0f
/* Nominal Speed without Flux Weakening (unit : RPM)*/
#define NOMINAL_SPEED_RPM                               3000.0f
/* Maximum Speed with Flux Weakening (unit : RPM)*/
#define MAXIMUM_SPEED_RPM                               4000.0f 
/* Motor Rated Phase Current in RMS (unit : amps) */
#define NOMINAL_CURRENT_PHASE_RMS                       10.0f
/* Motor Peak Current in Amps */
#define NOMINAL_CURRENT_PEAK      (float)(NOMINAL_CURRENT_PHASE_RMS * M_SQRT2)
/* Inertia of the motor shaft (unit : kg m^2)*/
#define MOTOR_SHAFT_INERTIA         0.000029f 

/** Encoder Parameters **/
/* 17 bit absolute encoder */
#define ENCODER_BIT_RESOLUTION  17
/* Counts Per Revolution - CPR = 2^ENCODER_BIT_RESOLUTION */
#define ENCODER_CPR        131072.0f
/* Encoder ID */    
#define ENCODER_ID      17

/******************************************************************************/    
/* Motor control parameters */
/* PI controllers tuning values - */     
/* D Control Loop Coefficients */
#define	Q_CURRCNTR_PTERM    1.36f
#define	Q_CURRCNTR_ITERM    0.03703f

/* Q Control Loop Coefficients */
#define D_CURRCNTR_PTERM    1.36f
#define D_CURRCNTR_ITERM    0.03703f

/* Speed Control Loop Coefficients */
/*J = J motor*/   /* fc =100Hz, PM = 50*/
#define SPEEDCNTR_PTERM     0.0134f 
#define SPEEDCNTR_ITERM     0.000055921f
#define SPEEDCNTR_OUTMAX    NOMINAL_CURRENT_PEAK

/* Position Control Loop Coefficients */
#define POSITION_PID_PTERM      0.0988f
#define POSITION_PID_ITERM      0.00000730f
#define POSITION_PID_DTERM      0.000152f
#define POSITION_PID_DFILTER_W     2000.6f 
#define POSITION_PID_OUTMAX     NOMINAL_SPEED_RPM

/* Filter constant definitions  */
/* Velocity filter cut off frequency (unit : Hz)*/
#define VELOCITY_FILTER_CUTOFF_FREQUENCY    100.0f 
/******************************************************************************/
/******************************************************************************/

/* Encoder interface estimator parameters */
/* Tracking loop parameters */ 
#define ZETA_TL         1.0f
#define TAU_TL          0.0005f

    
/*Fault parameters*/
/* Overcurrent fault limit(software) - phase current (unit : amps)*/
#define OC_FAULT_LIMIT_PHASE                            15.0f  
/* Overcurrent fault limit(comparator and Fault PCI) - bus current (unit : amps)*/
#define OC_FAULT_LIMIT_DCBUS                            19.0f  
    
/* Rotor locking parameters */
/* Lock time for Motor's poles alignment (unit : seconds)*/
#define LOCK_TIME_SEC                                   0.5f
/* Locking Current (unit : amps)*/
#define LOCK_CURRENT                                    2.00f
 
    
// </editor-fold>

#ifdef __cplusplus
}
#endif

#endif	/* end of __MOTOR_PARAMS_LEADSHINE24_EH_M17_H */
