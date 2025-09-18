// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file braking.c
 *
 * @brief This module implements the braking operation.
 *
 * Component: BRAKING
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

#include "braking.h"
#include "util.h"
#include "board_service.h"

// </editor-fold>


/**
 * @brief   Initializes the braking control module.
 *
 * This function must be called once during system initialization before executing 
 * brake control logic.
 *
 * @param pBrake   Pointer to the braking control structure 
 *                         (MC1APP_BRAKING_T) to be initialized.
 *
 * @return  None
 */
void MCAPP_BrakingInit(MC1APP_BRAKING_T * pBrake)
{    
    pBrake->mode = BRAKING_MODE;
            
    pBrake->brakeCurrentPeak = PEAK_BRAKE_CURRENT;
    pBrake->brakeCurrentAverage = AVERAGE_BRAKING_CURRENT;
    pBrake->brakeThresholdVoltage = MAX_VOLTAGE_THRESHOLD;
    pBrake->brakeThresholdDCCurrent = DC_LINK_CURRENT_THRESHOLD;
}

/**
 * @brief   Executes the Brake PWM control routine.  
 *
 * This function monitors the DC link voltage and activates/deactivates 
 * the brake PWM based on the configured threshold. It ensures safe 
 * dissipation of excess energy through the braking resistor.  
 *
 * @param pBrake   Pointer to the braking control structure .  
 *
 * @return  None
 */
void MCAPP_BrakePWM_Execute(MC1APP_BRAKING_T *pBrake)
{
    const float vdc = *(pBrake->pVdc);
    const float IqRef = *pBrake->pIqRef;
    const float IdRef = *pBrake->pIdRef;
    const float vq = *pBrake->pVq;
    const float vd = *pBrake->pVd;
    
    if(pBrake->mode == 1)
    {
        /* Mode 1: Dynamic calculation of braking current and PWM duty */
        /* Calculate instantaneous power: P = 3/2 * (vd*id + vq*iq) */
        pBrake->power = (vd*IdRef + vq*IqRef)* 1.5f ;
        pBrake->dcLinkCurrent = pBrake->power/(vdc);
        LowPassFilter((pBrake->dcLinkCurrent), IDC_FILTER_COEF, &pBrake->dcLinkCurrentFilt);
        
        pBrake->brakeCurrentAverage = -(pBrake->dcLinkCurrentFilt)+ pBrake->Ioffset ;
        
        SaturateFloat(&pBrake->brakeCurrentAverage, 0, pBrake->brakeCurrentPeak);
        
        /* Check if the DC link voltage exceeds the brake threshold voltage, or
         * if both the average brake current exceeds its threshold and the DC link voltage is above nominal value. */
        if((vdc > pBrake->brakeThresholdVoltage) || 
            ((pBrake->brakeCurrentAverage > pBrake->brakeThresholdDCCurrent)&&(vdc > BRAKE_DC_LINK_VOLTAGE)) )
        {
            pBrake->brakePWM_Duty = (pBrake->brakeCurrentAverage/pBrake->brakeCurrentPeak);    
        }
        else
        {
            pBrake->brakePWM_Duty = 0;
        }
    }
    else if(pBrake->mode == 2)
    {
        /* Mode 2: Fixed average braking current and duty */
        pBrake->brakeCurrentAverage = AVERAGE_BRAKING_CURRENT;
        
        if(vdc > pBrake->brakeThresholdVoltage)
        {
            pBrake->brakePWM_Duty = (pBrake->brakeCurrentAverage/pBrake->brakeCurrentPeak); 
        }
        else
        {
            pBrake->brakePWM_Duty = 0;
        }
    }
    
    HAL_SetBrakePWM( pBrake->brakePWM_Duty * pBrake->brakePWM_Period );
}



