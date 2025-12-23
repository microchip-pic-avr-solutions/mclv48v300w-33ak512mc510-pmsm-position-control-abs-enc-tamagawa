// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file api.c
 *
 * @brief This module implements the application interface routines.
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
    
#ifdef __XC16__  // See comments at the top of this header file
    #include <xc.h>
#endif // __XC16__

#include <stdint.h>
#include <stdbool.h>

#include "api.h"
#include "util.h"
#include "mc1_user_params.h"
#include "motion_control_types.h"

// </editor-fold> 

// <editor-fold defaultstate="collapsed" desc="Function Declarations ">



// </editor-fold> 

// <editor-fold defaultstate="collapsed" desc="Global Variables  ">
MCAPP_API_DATA_T apiData;
// </editor-fold>

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">
/**
 * @brief Updates or interface motor control data with API structure.
 *
 * This function reads user commands and motion parameters from the 
 * external interface structure (e.g., GUI or communication module ) 
 * and updates the internal motor control variables accordingly.
 *
 * @param Pointer to the motor data structure (MC1APP_DATA_T)
 */
void MCAPP_InterfaceAPIData(MC1APP_DATA_T *pMCData)
{
    /* Set API data */
    pMCData->positionCmdDegree1 = apiData.positionCmdDegree1;
    pMCData->positionCmdDegree2 = apiData.positionCmdDegree2;
    
    bool posModeChange = pMCData->profileModeCmd ;
    
    if(posModeChange^(POSITION_COMMAND_MODE == 1))
    {
        apiData.profileMode = PROFILE_MODE_REPEAT;
    }
    else 
    {
        apiData.profileMode = PROFILE_MODE_TRACKING;
    }

    if((pMCData->load.profileMode != apiData.profileMode)&&(pMCData->load.profileComplete))
    {
        MCAPP_ResetProfile(&pMCData->load);
        pMCData->load.profileMode = apiData.profileMode;
    }
    
    if((pMCData->load.profileSelect != apiData.motionProfile)&&(pMCData->load.profileComplete))
    {
        MCAPP_ResetProfile(&pMCData->load);
        pMCData->load.profileSelect = apiData.motionProfile;
    }
   
    if((pMCData->controlScheme.controlMode) != apiData.controlMode)
    {
        MCAPP_ResetProfile(&pMCData->load);
        pMCData->controlScheme.controlMode = apiData.controlMode;
    }
    
    if(apiData.enableMotionParamUpdate)
    {
        float MaxVelocityRadpSec =  apiData.MaxVelocity * RPM_TO_RAD_PER_SEC;

        SaturateFloat( &apiData.MaxAcceleration, 1.0f, (0.99f*MaxVelocityRadpSec/pMCData->load.sCurveProfile.deltaT)  );
        SaturateFloat( &apiData.MaxDeceleration, 1.0f, (0.99f*MaxVelocityRadpSec/pMCData->load.sCurveProfile.deltaT)  );

        pMCData->load.rampProfile.maxSpeed = MaxVelocityRadpSec;

        pMCData->load.secondProfile.maxSpeed = MaxVelocityRadpSec ;
        pMCData->load.secondProfile.maxAcceleration = apiData.MaxAcceleration ;
        pMCData->load.secondProfile.maxDeceleration = apiData.MaxDeceleration ;

        pMCData->load.sCurveProfile.maxSpeed = MaxVelocityRadpSec ;
        pMCData->load.sCurveProfile.maxAcceleration = apiData.MaxAcceleration ;

        SaturateFloat( &apiData.MaxJerk, 1.0f, (0.99f*pMCData->load.sCurveProfile.maxAcceleration/pMCData->load.sCurveProfile.deltaT)  );
        pMCData->load.sCurveProfile.maxJerk = apiData.MaxJerk;
    }
    /* Get API data */
    apiData.positionRefDegree = (pMCData->controlScheme.ctrlParam.positionRef)*(360.0f/ENCODER_CPR);
    apiData.positionMeasureDegree = ((float)pMCData->controlScheme.encoder.positionCountOut)*(360.0f/ENCODER_CPR);
    apiData.speedRefRPM = pMCData->controlScheme.piSpeed.inReference;
    apiData.speedMeasRPM = pMCData->controlScheme.piSpeed.inMeasure;
}


/**
 * @brief Initializes the API data structure with predefined user parameters.
 *
 * This function sets default values in the API data structure using the 
 * parameters defined in the user configuration headers.
 */
void MCAPP_InitializeAPIData(void)
{
    apiData.controlMode = CONTROL_MODE;

    if(POSITION_COMMAND_MODE == 1)
    {
        apiData.profileMode = PROFILE_MODE_REPEAT;
    }
    else if(POSITION_COMMAND_MODE == 0)
    {
        apiData.profileMode = PROFILE_MODE_TRACKING;
    }
    
    apiData.motionProfile = MOTION_PROFILE;
    
    apiData.positionCmdDegree1 = START_POSITION;
    apiData.positionCmdDegree2 = END_POSITION;
    apiData.MaxVelocity = SCURVE_PROFILE_MAX_VELOCITY;
    apiData.MaxAcceleration = SCURVE_PROFILE_MAX_ACCELERATION;
    apiData.MaxDeceleration = SCURVE_PROFILE_MAX_ACCELERATION;
    apiData.MaxJerk = SCURVE_PROFILE_MAX_JERK; 
}

// </editor-fold>
