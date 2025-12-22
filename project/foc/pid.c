// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file pid.c
 *
 * @brief This module implements Proportional Integral Derivative(PID) and PI controllers.
 *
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
#include "pid.h"
#include "util.h"
// </editor-fold>

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">

/**
* <B> Function: MC_ControllerPIDUpdate(MC_PID_T *, int8_t)  </B>
*
* @brief Function implementing PID Controller.
*        
* @param Pointer to the data structure containing PID Controller inputs.
* @param Saturation state of inner control loops.
* @return none.
* 
* @example
* <CODE> MC_ControllerPIDUpdate(&piInputId, satState); </CODE>
*
*/

void MC_ControllerPIDUpdate(MC_PID_T *pPID, int8_t extSatState)
{
    float error;
    float outUnsat;
    float dFilt;

    MC_PIDPARAMS_T *pParam = &pPID->param;
    MC_PIDSTATE_T *pstateVar= &pPID->stateVar;
    
    /* Parallel form implementation of PID controller */
    error  = pPID->inReference - pPID->inMeasure;
    
    /* Filtered Derivative term calculation using Backward Euler discretization:
     * yd(k) = 1 / (1 + wd*Ts) * ( yd(k-1) + kd*wd*(e(k) - e(k-1)) )
     * where:
     *   - wd is the cutoff frequency in rad/s 
     *   - Ts is the sampling time
     *   - kd is the derivative gain
     * Note: wd is selected high enough above the control bandwidth 
     * to effectively reduce noise.
     *  */
    dFilt = 1/(1 + pParam->wd*pParam->Ts); 
    
    pstateVar->filtDerivative = dFilt*(pstateVar->filtDerivative + 
            pParam->kd*pParam->wd*(error - pstateVar->prevError));
    
    SaturateFloat(&pstateVar->filtDerivative, pParam->outMin , pParam->outMax );
    
    pstateVar->prevError = error;
    
    outUnsat  = pstateVar->integrator + pParam->kp * error + pstateVar->filtDerivative;

    if( outUnsat > pParam->outMax )
    {
        pPID->output = pParam->outMax;

        pstateVar->satState = 1;
    }
    else if( outUnsat < pParam->outMin )
    {
        pPID->output = pParam->outMin;

        pstateVar->satState = -1;
    }
    else
    {
        if( (extSatState == 0)||( extSatState*error < 0 ) )
        {
            pstateVar->integrator = pstateVar->integrator + pParam->ki * error ;
        }
        pstateVar->satState = 0;
        pPID->output = outUnsat;
    }
    
}

/**
* <B> Function: MC_ControllerPIDReset(MC_PID_T *, float)  </B>
*
* @brief Function to reset PID Controller integrator value.
*        
* @param Pointer to the data structure containing PID Controller inputs.
* @param Reset value
* @return none.
* 
* @example
* <CODE> MC_ControllerPIDReset(&pidInput, resetValue); </CODE>
*
*/
void MC_ControllerPIDReset(MC_PID_T *pPID, float resetValue)
{
    pPID->stateVar.integrator = resetValue;
}


/**
* <B> Function: MC_ControllerPIUpdate(MC_PI_T *, int8_t)  </B>
*
* @brief Function implementing PI Controller.
*        
* @param Pointer to the data structure containing PI Controller inputs.
* @param Saturation state of inner control loops.
* @return none.
* 
* @example
* <CODE> MC_ControllerPIUpdate(&piInputId, satState); </CODE>
*
*/

void MC_ControllerPIUpdate(MC_PI_T *pPI, int8_t extSatState)
{
    float error;
    float outUnsat;

    MC_PIPARAMS_T *pParam = &pPI->param;
    MC_PISTATE_T *pstateVar= &pPI->stateVar;
    
    /* Parallel form implementation of PI controller */
    error  = pPI->inReference - pPI->inMeasure;
    
    outUnsat  = pstateVar->integrator + pParam->kp * error + pPI->feedForwardTerm;

    if( outUnsat > pParam->outMax )
    {
        pPI->output = pParam->outMax;

        pstateVar->satState = 1;
    }
    else if( outUnsat < pParam->outMin )
    {
        pPI->output = pParam->outMin;

        pstateVar->satState = -1;
    }
    else
    {
        if( (extSatState == 0)||( extSatState*error < 0 ) )
        {
            pstateVar->integrator = pstateVar->integrator + pParam->ki * error ;
        }
        pstateVar->satState = 0;
        pPI->output = outUnsat;
    }
    
}

/**
* <B> Function: MC_ControllerPIReset(MC_PI_T *, float)  </B>
*
* @brief Function to reset PI Controller integrator value.
*        
* @param Pointer to the data structure containing PI Controller inputs.
* @param Reset value
* @return none.
* 
* @example
* <CODE> MC_ControllerPIReset(&piInput, resetValue); </CODE>
*
*/
void MC_ControllerPIReset(MC_PI_T *pPI, float resetValue)
{
    pPI->stateVar.integrator = resetValue;
}


// </editor-fold>