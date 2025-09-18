// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file braking.h
 *
 * @brief This module includes the parameters and configuation for Braking operation
 *
 * Component: Braking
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

#ifndef __BRAKING_H
#define __BRAKING_H

#ifdef __cplusplus
extern "C" {
#endif

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <stdint.h>
#include <stdbool.h>
    
#include "pwm.h"
#include "motor_types.h"
    
// </editor-fold>
    
// <editor-fold defaultstate="collapsed" desc="DEFINITIONS ">
/* 
 * Define ENABLE_DYNAMIC_BRAKING to enable brake PWM control when the DC link 
 * voltage exceeds the specified limit. 
 * Undefine ENABLE_DYNAMIC_BRAKING to disable brake PWM functionality.
 */
#undef ENABLE_DYNAMIC_BRAKING   
    
    
/** Braking resistor value in Ohms.
 *
 * The braking resistor dissipates excess regenerative energy from the DC link 
 * during motor deceleration or overvoltage events. The resistance and power 
 * rating must be selected according to application requirements and design 
 * considerations.
 *
 * Design considerations for selecting the resistor:
 *  - Maximum braking current or DC link current to be handled
 *  - Deceleration power, braking duration, frequency of braking events
 *
 * Actual power dissipation depends on:
 *  - Motor speed and commanded deceleration rate
 *  - Total load and motor inertia
 *  - Motor and inverter power losses
 * 
 * Mechanical energy dissipated during deceleration:
 *    E_dec = 0.5 * J * (?_initial² ? ?_final²) ? Friction losses
 *
 * Power to be dissipated in the braking resistor:
 *    P_brake = P_dec ? (Motor + Inverter electrical losses)
 */
#define BRAKE_RESISTOR_VALUE   4.4f

/* Nominal DC link voltage for the brake circuit in volts (V) */    
#define BRAKE_DC_LINK_VOLTAGE       24.0f

/* DC link voltage threshold (in Volts) above which the brake PWM is enabled. */   
#define MAX_VOLTAGE_THRESHOLD      24.5f
    
/* Peak braking current, in amperes (A)*/
#define PEAK_BRAKE_CURRENT    	BRAKE_DC_LINK_VOLTAGE/BRAKE_RESISTOR_VALUE
 
/* Braking mode selection 
 * 1 = Variable duty mode: Dynamic calculation of PWM duty from active power, 
 * 2 = Fixed duty mode: Duty calculated from AVERAGE_BRAKING_CURRENT required during deceleration */
#define BRAKING_MODE    1   
     
/* Average braking current expected during operation, in amperes (A). 
 * For BRAKING_MODE = 2 */
#define AVERAGE_BRAKING_CURRENT    1.2f
    
/* DC link current threshold (in Amps) above which the brake PWM is enabled. 
 * For BRAKING_MODE = 1 */
#define DC_LINK_CURRENT_THRESHOLD    0.7f

/* Filter coefficient for DC link current */    
#define IDC_FILTER_COEF    0.1f 

// </editor-fold>

    
// <editor-fold defaultstate="collapsed" desc="VARIABLE TYPE DEFINITIONS ">

typedef struct
{
    uint8_t
        mode; // Braking mode selection

    float
        brakePWM_Duty,                  // PWM duty cycle for brake control
        brakePWM_Period,                // PWM period for brake control
        brakeThresholdVoltage,          // DC link voltage threshold for braking activation
        brakeThresholdDCCurrent,        // DC link current threshold for braking activation
        brakeCurrentAverage,            // Average braking current
        brakeCurrentPeak,               // Peak braking current
        dcLinkCurrent,                  // Estimated DC link current
        dcLinkCurrentFilt,              // Filtered DC link current
        Ioffset,                        // Estimated IDC offset
        power;                          // Estimated active power

    const float
        *pVdc,                          // Pointer to measured DC link voltage
        *pVq,                           // Pointer to q-axis voltage reference
        *pVd,                           // Pointer to d-axis voltage reference
        *pIqRef,                        // Pointer to q-axis current reference
        *pIdRef;                        // Pointer to d-axis current reference
    
} MC1APP_BRAKING_T;



// </editor-fold>
    
// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">

void MCAPP_BrakingInit(MC1APP_BRAKING_T *);
void MCAPP_BrakePWM_Execute(MC1APP_BRAKING_T *);

// </editor-fold>


#ifdef __cplusplus
}
#endif

#endif /* end of __BRAKING_H */
