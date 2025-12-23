// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file mc1_calc_params.h
 *
 * @brief This file has definitions used in the application to run motor 1,
 *        calculated based on associated user parameter header file
 *        mc1_user_params.h.
 *
 * Component: BOARD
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

#ifndef __MC1_CALC_PARAMS_H
#define __MC1_CALC_PARAMS_H

#ifdef __cplusplus
extern "C" {
#endif

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <stdint.h>
#include <math.h>
    
#include "mc1_user_params.h"
#include "util.h"
#include "adc.h"
#include "pwm.h"
// </editor-fold>

// <editor-fold defaultstate="expanded" desc="DEFINITIONS/MACROS ">
      
#define MC1_LOOPTIME_SEC      (float)(LOOPTIME_SEC)
  
#define ADC_CURRENT_SCALE     (float)(MC1_PEAK_CURRENT/32768.0f)
      
/*Maximum utilizable Voltage Limit in closed loop control*/
#define VMAX_CLOSEDLOOP_CONTROL  ((float)DCBUS_UTILIZATION_FACTOR*DC_LINK_VOLTAGE/SQRT_3)     

/* Motor parameters */    
#define MOTOR_BEMF_CONSTANT_ELEC      (float)(((((MOTOR_BEMF_CONSTANT_MECH/SQRT_3)*60.0f)/1000.0f)/(2.0f*M_PI))/POLE_PAIRS)  
    
/* Current controller output limits */
#define D_CURRCNTR_OUTMAX   VMAX_CLOSEDLOOP_CONTROL
#define Q_CURRCNTR_OUTMAX   VMAX_CLOSEDLOOP_CONTROL
 
    
/* Tracking loop parameters  : Kp = (2*zeta_TL/tau_TL) */
#define TL_KP   (2*ZETA_TL/TAU_TL)*(M_PI/Q15_MAX)*(60/(2*M_PI*POLE_PAIRS))
#define TL_KI_TS   (MC1_LOOPTIME_SEC/(TAU_TL * TAU_TL))*(M_PI/Q15_MAX)*(60/(2*M_PI*POLE_PAIRS))
/* Delta Ts factor: */
#define	DELTA_T_Q30             (float)(MC1_LOOPTIME_SEC *(2.0f/60.0f)*POLE_PAIRS * Q30_MAX)


/* Home offset from zero position, in QEI counts */
#define HOME_OFFSET_COUNTS    (HOME_OFFSET_DEGREES * ENCODER_CPR/360.0f)  

/* Motor torque constant KT */    
#define MOTOR_TORQUE_CONSTANT       (float)(1.5f*POLE_PAIRS*MOTOR_BEMF_CONSTANT_ELEC)
   
/* Velocity filter parameters  */    
#define TAU_VELESTIM                (float)(1.0f/(2.0f*M_PI*VELOCITY_FILTER_CUTOFF_FREQUENCY))
#define KFILTER_VELESTIM            (float)(MC1_LOOPTIME_SEC/(MC1_LOOPTIME_SEC+TAU_VELESTIM))
    
/* Rotor Lock parameters*/
/* Locking Time in counts of PWM switching interval*/      
#define LOCK_TIME_COUNTS            LOCK_TIME_SEC/MC1_LOOPTIME_SEC
/* Locking Voltage (unit : volts) */
#define LOCKING_VOLTAGE             (float)((LOCK_CURRENT * MOTOR_PER_PHASE_RESISTANCE) )
       
/* Square of Maximum Voltage */
#define MAX_VOLTAGE_SQUARE          ((float)VMAX_CLOSEDLOOP_CONTROL*VMAX_CLOSEDLOOP_CONTROL)
    
/* Comparator reference for PWM Fault PCI from DC Bus current*/
#define CMP_REF_DCBUS_FAULT         (uint16_t)(((OC_FAULT_LIMIT_DCBUS*HALF_ADC_COUNT)/MC1_PEAK_CURRENT)+HALF_ADC_COUNT)

/* Motion parameters */  
#define REPEAT_MOTION_DELAY     (float)(REPEAT_MOTION_DELAY_SEC/MC1_LOOPTIME_SEC)
    
/* S Ramp Filter parameters */
#define TAU_SRAMP_FILTER          (float)(1.0f/(2.0f*M_PI*8.0f))
#define K_SRAMP_FILTER            (float)(MC1_LOOPTIME_SEC/(MC1_LOOPTIME_SEC+TAU_SRAMP_FILTER))    
// </editor-fold>

#ifdef __cplusplus
}
#endif

#endif	/* end of __MC1_CALC_PARAMS_H */
