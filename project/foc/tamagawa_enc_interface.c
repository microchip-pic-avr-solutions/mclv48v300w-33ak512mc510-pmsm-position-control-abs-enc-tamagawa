// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file tamagawa_enc_interface.c
 *
 * @brief   Implements the Absolute Encoder interface operations for Tamagawa encoder,
 *          including speed estimation and commutation angle calculation.
 * 
 * This reference implementation provides functionality for obtaining both single-turn 
 * and multi-turn absolute position. It also includes provisions for performing EEPROM 
 * read/write operations and resetting encoder error flags.
 * 
 * @note   The encoder interface must be properly configured according 
 *         to the application requirements
 * 
 * Component: ESTIMATOR - Tamagawa Absolute Encoder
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
#include <math.h>
#include <xc.h>

#include "tamagawa_enc_interface.h"

// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="Definitions ">

#define BAUDRATE_DIVIDER    9 // 100M/(4*(9+1)) = 2.5M,  BRGS =1

#define MAX_DMA_BUFFER_SIZE  11

// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="VARIABLES ">

MCAPP_TAMAGAWA_ENCODER_T *pAbsEncoder;

// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="STATIC FUNCTIONS ">

static void UART_Init(void);
static uint8_t UART_Write(uint8_t );
static void MCAPP_TrackingLoop(MCAPP_TAMAGAWA_TLOOP_T *, int16_t);
static void MCAPP_TrackingLoopInit(MCAPP_TAMAGAWA_TLOOP_T *, int16_t, float);
static void ConfigureRequestTransport(MCAPP_TAMAGAWA_PROTOCOL_T *, uint8_t);
static void TransmitService(uint8_t* ,uint8_t);

// </editor-fold>

/**
* <B> Function: MCAPP_TamagawaEncoderService(MCAPP_TAMAGAWA_ENCODER_T*) </B>
*
* @brief Executes the Tamagawa absolute encoder service routine.
* This function processes the data from Tamagawa absolute encoder and updates
* the parameters.
*
* This function provides a reference implementation for:
* - Obtaining single-turn or multi-turn absolute position
* - Performing EEPROM write/read operations
* - Resetting encoder error flags
* Note: This implementation should be adjusted as per the specific application requirements.
*
* @param Pointer to the data structure containing Tamagawa encoder interface parameters.
* @return None.
* @example
* <CODE> MCAPP_TamagawaEncoderService(&encoder); </CODE>
*
*/
void MCAPP_TamagawaEncoderService(MCAPP_TAMAGAWA_ENCODER_T *pEncoder)
{
    
    switch (pEncoder->encState)
    {
        case ENC_INIT:
            
            ConfigureRequestTransport(&pEncoder->tamagawa, T_DATA_ID_3);
            pEncoder->transmitEnable = 1;
            
            pEncoder->encState = ENC_CHECK;
                    
            break;
            
        case ENC_CHECK:

            pEncoder->crcStatus = TamagawaExtractResponseData(&pEncoder->tamagawa, &pEncoder->dma_uartRx[0]);
            
            uint8_t almc = pEncoder->tamagawa.response.ALMC;
            
            if(pEncoder->mode == SINGLE_TURN_ABSOLUTE)
            {
                if( (almc & ALMC_SINGLE_TURN_MASK) != 0)
                {
                    pEncoder->encState = ENC_ERROR;
                }
                else if(pEncoder->tamagawa.response.ENID == pEncoder->encoderID )
                {
                    ConfigureRequestTransport(&pEncoder->tamagawa, T_DATA_ID_0);
                    pEncoder->transmitEnable = 1;
                    pEncoder->encState = ENC_READY;
                }
            }
            else if(pEncoder->mode == MULTI_TURN_ABSOLUTE)
            {
                if(almc != 0)
                {
                    pEncoder->encState = ENC_ERROR;
                }
                else if(pEncoder->tamagawa.response.ENID == pEncoder->encoderID )
                {
                    ConfigureRequestTransport(&pEncoder->tamagawa, T_DATA_ID_3);
                    pEncoder->transmitEnable = 1;
                    pEncoder->encState = ENC_READY;
                }
            }
            else if(pEncoder->mode == EEPROM_WRITE_OPERATION)
            {
                if((almc & ALMC_SINGLE_TURN_MASK) != 0)
                {
                    pEncoder->encState = ENC_ERROR;
                }
                else if(pEncoder->tamagawa.response.ENID == pEncoder->encoderID )
                {
                    ConfigureRequestTransport(&pEncoder->tamagawa, T_DATA_ID_6);
                    pEncoder->transmitEnable = 1;
                    pEncoder->encState = ENC_EEPROM_WRITE;
                }
            }
            else if(pEncoder->mode == RESET_ALL_ERRORS)
            {
                if((almc & ALMC_SINGLE_TURN_MASK) != 0)
                {
                    pEncoder->encState = ENC_ERROR;
                }
                else if(pEncoder->tamagawa.response.ENID == pEncoder->encoderID )
                {
                    ConfigureRequestTransport(&pEncoder->tamagawa, T_DATA_ID_7);
                    pEncoder->transmitEnable = 1;
                    pEncoder->encState = ENC_RESET_ERROR;
                }
            }

            break;
            
        case ENC_READY:
            
            pEncoder->crcStatus = TamagawaExtractResponseData(&pEncoder->tamagawa, &pEncoder->dma_uartRx[0]);
            
            if(pEncoder->mode == MULTI_TURN_ABSOLUTE)
            {
                if(pEncoder->tamagawa.response.SF != 0)
                    pEncoder->encState = ENC_ERROR;
            }
            else
            {               
                if( (pEncoder->tamagawa.response.SF & SF_SINGLE_TURN_ERROR_MASK) != 0)
                    pEncoder->encState = ENC_ERROR;
            }
                
            break;
            
        case ENC_RESET_ERROR:

            if( ++pEncoder->transmitCount  >= TRANSMIT_ATTEMPTS_FOR_RESET)
            {
                pEncoder->transmitEnable = 0;
            } 
            
            pEncoder->crcStatus = TamagawaExtractResponseData(&pEncoder->tamagawa, &pEncoder->dma_uartRx[0]);
            
            break;
            
        case ENC_EEPROM_WRITE:
            
            if( ++pEncoder->transmitCount  >= 1)
            {
                pEncoder->transmitEnable = 0;
            }  

            pEncoder->crcStatus = TamagawaExtractResponseData(&pEncoder->tamagawa, &pEncoder->dma_uartRx[0]);
            
            /* The completion of writing data to EEPROM is at 18ms max after receiving its request */
            if(pEncoder->delayCounter > EEPROM_WRITE_DELAY_COUNT)
            {
                ConfigureRequestTransport(&pEncoder->tamagawa, T_DATA_ID_D);
                pEncoder->transmitEnable = 1;
                pEncoder->encState = ENC_EEPROM_READ;
                pEncoder->delayCounter = 0;
            }
            else
            {
                pEncoder->delayCounter++;
            }

            break;
            
        case ENC_EEPROM_READ:
            
            if( ++pEncoder->transmitCount  >= 1)
            {
                pEncoder->transmitEnable = 0;
            } 

            pEncoder->crcStatus = TamagawaExtractResponseData(&pEncoder->tamagawa, &pEncoder->dma_uartRx[0]);
            
            break;
            
        case ENC_ERROR:

            pEncoder->transmitEnable = 0;
            
            break;
    }

    if(pEncoder->crcStatus == RECEIVE_ERROR_CRC)
    {
        pEncoder->encoderError.crcError = 1;
        pEncoder->encState = ENC_ERROR;
    }
    
    /* Get Encoder error or alarm data in Status Field */
    pEncoder->encoderError.countingError 
            = (bool)(pEncoder->tamagawa.response.SF & ENC_ERR_COUNTING);   
    pEncoder->encoderError.delimiterError 
            = (bool)(pEncoder->tamagawa.response.SF & ALARM_DELIMITER_ERROR);       
    pEncoder->encoderError.multiTurnOrBatteryError 
            = (bool)(pEncoder->tamagawa.response.SF & ENC_ERR_MULTITURN_OR_BATTERY);     
    pEncoder->encoderError.parityError 
            = (bool)(pEncoder->tamagawa.response.SF & ALARM_PARITY_ERROR);  
    
    /* Get single-turn position count */
    pEncoder->singleTurnPositionCount = pEncoder->tamagawa.response.ABS;
    
    pEncoder->multiTurnData = (int16_t)pEncoder->tamagawa.response.ABM;

    if(pEncoder->mode == MULTI_TURN_ABSOLUTE)
    {
        pEncoder->rotationCount = pEncoder->multiTurnData;
    }
    else
    {
        if((pEncoder->positionCounterValuePrev - pEncoder->singleTurnPositionCount) > (pEncoder->CPR >>1) )
        {
            pEncoder->rotationCount ++;
        }
        if((pEncoder->positionCounterValuePrev - pEncoder->singleTurnPositionCount) < -(pEncoder->CPR >>1) )
        {
            pEncoder->rotationCount --;
        }
        pEncoder->positionCounterValuePrev = pEncoder->singleTurnPositionCount;
    }

}

/**
* <B> Function: MCAPP_TamagawaEncoderInterfaceStep(MCAPP_TAMAGAWA_ENCODER_T*) </B>
*
* @brief Executes the encoder interface algorithm to compute the
* mechanical position, speed, and electrical commutation angle.
*
* @param Pointer to the data structure containing Tamagawa encoder interface parameters.
* @return None.
* @example
* <CODE> MCAPP_TamagawaEncoderInterfaceStep(&encoder); </CODE>
*
*/
void MCAPP_TamagawaEncoderInterfaceStep(MCAPP_TAMAGAWA_ENCODER_T *pEncoder)
{
    const MCAPP_MOTOR_T *pMotor = pEncoder->pMotor;    
      
    pEncoder->positionCountOut = ( pEncoder->rotationCount * pEncoder->CPR)+ 
            pEncoder->singleTurnPositionCount +
            pEncoder->homeOffsetCount;
       
    /* Convert 17bit single-turn position data to Q15 mechanical angle */
    pEncoder->qThetaM = (int16_t)( pEncoder->tamagawa.response.ABS>>(pEncoder->encBitResolution-16) ); 
    pEncoder->qThetaE = (int16_t)(pEncoder->qThetaM * pMotor->polePairs );
    pEncoder->thetaEleRad = ((float)pEncoder->qThetaE)*Q15_TO_RADIAN;

    if(pEncoder->encReady == 0)
    {    
        MCAPP_TrackingLoopInit(&pEncoder->tLoop, pEncoder->qThetaE, 0);
        pEncoder->speedRPM = 0;
        if(pEncoder->encState == ENC_READY)
        {
           pEncoder->encReady = 1 ;
        }
    }
    else
    {
        MCAPP_TrackingLoop(&pEncoder->tLoop, pEncoder->qThetaE);
        LowPassFilter(pEncoder->tLoop.omegaOut, pEncoder->speedFilterCoef, &pEncoder->speedRPM); 
    }
 }

/**
* @brief  Interrupt Service Routine (ISR) for the CCT interrupt.
*
* This ISR is triggered by the CCT interrupt event and is synchronized with
* the PWM compare event to align communication with motor control timing.
*
* <CODE>  // This function is called automatically on CCT interrupt </CODE>
*
*/
void __attribute__((__interrupt__,no_auto_psv)) MC1_CCT_INTERRUPT()
{ 
    TransmitService(pAbsEncoder->uartTx, pAbsEncoder->tamagawa.requestSize );
    
    MC1_ClearCCP1EdgeCompareEvent(); 
    MC1_ClearCCTIF();
}


/**
* <B> Function: MCAPP_TamagawaEncoder_Config(MCAPP_TAMAGAWA_ENCODER_T*) </B>
*
* @brief  Configures the Tamagawa Absolute Encoder interface structure .
*
* @param  pEncoder Pointer to the data structure containing Tamagawa Encoder
* interface parameters.
* @return None.
* @example
* <CODE> MCAPP_TamagawaEncoder_Config(&encoder); </CODE>
*
*/
void MCAPP_TamagawaEncoder_Config(MCAPP_TAMAGAWA_ENCODER_T *pEncoder)
{
    UART_Init();
    
    DMA0_ConfigAddress(pEncoder->dma_uartRx, MAX_DMA_BUFFER_SIZE);//define
    
    pAbsEncoder = pEncoder;
    
    pEncoder->tamagawa.requestADF = TAMAGAWA_ADF;
    pEncoder->tamagawa.requestEDF = TAMAGAWA_EDF;
}

/**
* <B> Function: MCAPP_TamagawaEncoderInterface_Init(MCAPP_TAMAGAWA_ENCODER_T* ) </B>
*
* @brief Function initializes the Tamgawa absolute encoder state variables.
*        
* @param  pointer to the data structure containing Tamagawa Encoder parameters.
* @return none.
* @example
* <CODE> MCAPP_TamagawaEncoderInterface_Init(&encoder); </CODE>
*
*/
void MCAPP_TamagawaEncoderInterface_Init(MCAPP_TAMAGAWA_ENCODER_T *pEncoder)
{
    pEncoder->tLoop.integratorPI = 0;
    pEncoder->encReady = 0;
    pEncoder->speedRPM = 0;
}


/**
* <B> Function: MCAPP_TrackingLoopInit(MCAPP_TLOOP_T*, int16_t, float) </B>
*
* @brief  Initializes the tracking loop data structure with initial angle and speed values.
*
* @param  Pointer to the data structure containing tracking loop parameters and state variables.
* @param  qThetaInit  Initial electrical angle value (in fixed-point Q15 format).
* @param  speedInit   Initial speed value in RPM.
* @example
* <CODE>  MCAPP_TrackingLoopInit(&tLoop, initialTheta, initialSpeed); </CODE>
*
*/
static void MCAPP_TrackingLoopInit(MCAPP_TAMAGAWA_TLOOP_T *pTLoop, int16_t qThetaInit, float speedInit)
{
    pTLoop->integratorPI = speedInit;
    pTLoop->qTheta  = qThetaInit ;
    pTLoop->qThetaStateVar = (int32_t)pTLoop->qTheta <<15;
}

/**
* <B> Function: MCAPP_TrackingLoop(MCAPP_TLOOP_T*, float) </B>
*
* @brief  Executes the tracking loop algorithm to estimate speed.
*
* @param  Pointer to the data structure containing tracking loop parameters and state variables.
* @param  thetaIn  Input angle value to be tracked (in radians).
* @return None.
* @example
* <CODE>  MCAPP_TrackingLoop(&tLoop, measuredAngle); </CODE>
*
*/
static void MCAPP_TrackingLoop(MCAPP_TAMAGAWA_TLOOP_T *pTLoop, int16_t qthetaIn)
{    
    float thetaError = (float)( (int16_t)(qthetaIn - pTLoop->qTheta) );
    
    /* Parallel form implementation of PI controller */ 
    pTLoop->integratorPI = pTLoop->integratorPI + pTLoop->paramKi * thetaError ;
    float outUnsat  = pTLoop->integratorPI + pTLoop->paramKp * thetaError ;

    if( outUnsat > pTLoop->peakSpeed )
    {
        pTLoop->omegaOut = pTLoop->peakSpeed;
        pTLoop->integratorPI = pTLoop->peakSpeed;
    }
    else if( outUnsat < -pTLoop->peakSpeed )
    {
        pTLoop->omegaOut = -pTLoop->peakSpeed;
        pTLoop->integratorPI = -pTLoop->peakSpeed;
    }
    else
    {
        pTLoop->omegaOut = outUnsat;
    }
    
    /* Integrate the estimated rotor velocity to get estimated rotor angle */ 
    pTLoop->qThetaStateVar += (int32_t)( pTLoop->omegaOut * pTLoop->q30DeltaTs);
    pTLoop->qTheta = (int16_t)(pTLoop->qThetaStateVar >>15); 
}

/**
* <B> Function: ConfigureRequestTransport(MCAPP_PROTOCOL_TAMAGAWA_T*, uint8_t) </B>
*
* @brief  Configures the transport layer for a Tamagawa protocol request.
*
* This function sets up the necessary parameters in the Tamagawa protocol data structure
* to prepare a request for transmission, based on the specified data ID.
*
* @param  pTamagawa  Pointer to the Tamagawa protocol data structure containing transport parameters.
* @param  dataId     Identifier for the data to be requested or transmitted.
* @return None.
* @example
* <CODE>  ConfigureRequestTransport(&tamagawaProtocol, REQUEST_DATA_ID); </CODE>
*
*/
static void ConfigureRequestTransport(MCAPP_TAMAGAWA_PROTOCOL_T *pTamagawa, uint8_t dataId)
{
    pTamagawa->dataId = dataId;
    
    TamagawaGenerateRequest(pTamagawa, &pAbsEncoder->uartTx[0]);
    
    SCCP1_SetSecondaryCompareRegister(pTamagawa->requestSize*SINGLE_BYTE_TX_TIME_COUNT);
    
    DMA0_SetCount(pTamagawa->responseSize);
    
    pAbsEncoder->transmitCount = 0;
}

/**
* <B> Function: TransmitService(uint8_t*, uint8_t) </B>
*
* @brief  Handles the request transmit process over the UART module.
*
* @param  request  Pointer to the buffer containing the request data to be transmitted.
* @param  size     Number of bytes to transmit from the request buffer.
* @return None.
* @example
* <CODE>  TransmitService(requestBuffer, requestSize); </CODE>
*
*/
static void TransmitService(uint8_t* request, uint8_t size)
{
    if(pAbsEncoder->transmitEnable == 1)
    {
        uint8_t i = 0;
        while(i < size)
        {
            UART_Write(*(request + i)); 
            i++;
        }
    }
}


static void UART_Init(void) 
{
    UART2_InterruptReceiveDisable();
    UART2_InterruptReceiveFlagClear();
    UART2_InterruptTransmitDisable();
    UART2_InterruptTransmitFlagClear();
    UART2_Initialize();
    
    UART2_SpeedModeHighSpeed();
    UART2_BaudRateDividerSet(BAUDRATE_DIVIDER); 
    
    UART2_RxInterruptSelectBitsSet(0);
    
    UART2_ModuleEnable();  
    UART2_ReceiveEnable();
    UART2_TransmitModeEnable();
}

static uint8_t UART_Write(uint8_t character)
{
    return UART2_Write(character);
}