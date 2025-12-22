// <editor-fold defaultstate="collapsed" desc="Description/Instruction">
/**
 * @file tamagawa_enc_interface.h
 *
 * @brief This header file lists data type definitions and interface functions 
 * of the Absolute Encoder interface with T-format protocol
 *
 * Component: ESTIMATOR - Absolute Encoder(T-format)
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

#ifndef __TAMAGAWA_ENC_INTERFACE_H
#define __TAMAGAWA_ENC_INTERFACE_H

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <stdint.h>
#include <stdbool.h>

#include "uart2.h"
#include "dma.h"
#include "sccp1.h"
#include "measure.h"

#include "motor_types.h"
#include "util.h"
#include "tamagawa_protocol.h"

#include "mc1_user_params.h"  

// </editor-fold>

#ifdef __cplusplus  // Provide C++ Compatability
    extern "C" {
#endif

// <editor-fold defaultstate="expanded" desc="Definitions ">

/* Mask for extracting single-turn error bits from the ALMC field. */
#define ALMC_SINGLE_TURN_MASK  0b00011111  
/* Mask for extracting single-turn error bits from the Status field(SF) */        
#define SF_SINGLE_TURN_ERROR_MASK   0b11011111  
 
/* Number of transmit attempts in sequence needed to perform a reset operation. */
#define TRANSMIT_ATTEMPTS_FOR_RESET   11       
        
/* Delay count for EEPROM write completion.
 * The completion of writing data to EEPROM is at 18ms max after receiving 
 * its request, DELAY_COUNT = 18ms/62.5us = 290 */
#define EEPROM_WRITE_DELAY_COUNT    295   

/* Transmission time for a single byte (in SCCP timer counts) */       
#define SINGLE_BYTE_TX_TIME_COUNT     450
        
// </editor-fold>        
   
// <editor-fold defaultstate="expanded" desc="ENUMERATED CONSTANTS ">

/**
 * @brief  Absolute Encoder Interface State Enumeration
 *
 * This enumeration defines the possible states for the 
 * Absolute Encoder Interface state machine.
 */
typedef enum
{
    ENC_INIT = 0,         /* Initial state */
    ENC_CHECK = 1,        /* State for checking encoder status */
    ENC_READY = 2,        /* Encoder is ready for normal operation */
    ENC_ERROR = 3,        /* Error state: an error has been detected */
    ENC_RESET_ERROR = 4,  /* State for resetting error conditions */
    ENC_EEPROM_WRITE = 5, /* State for writing data to EEPROM */
    ENC_EEPROM_READ = 6,  /* State for reading data from EEPROM */
            
} MCAPP_TAMAGAWA_ENC_STATE_T;

/**
 * @brief  Tamagawa Absolute Encoder Operation modes enumeration
 */
typedef enum
{
    SINGLE_TURN_ABSOLUTE = 1,    /* Single-turn absolute position measurement */
    MULTI_TURN_ABSOLUTE = 2,     /* Multi-turn absolute position measurement */
    RESET_ALL_ERRORS = 3,        /* Operation mode for resetting all error conditions */
    EEPROM_WRITE_OPERATION = 4,  /* Operation mode for writing data to EEPROM */
            
} MCAPP_TAMAGAWA_ENC_MODE_T;


// </editor-fold>        
        
// <editor-fold defaultstate="collapsed" desc="TYPE DEFINITIONS ">

/**
 * @brief  Tracking Loop Data Structure
 *
 * This structure holds parameters and state variables for the Tracking-loop 
 * used for speed estimation.
 */
typedef struct
{
    float 
        paramKp,              /* Proportional gain for the PI controller */
        paramKi,              /* Integral gain for the PI controller */
        integratorPI,         /* Integrator state for the PI controller */
        peakSpeed,            /* Maximum or peak speed limit */
        omegaOut;             /* Output estimated speed in RPM */
        
    float 
        q30DeltaTs; /* Integration constant(or sampling time step factor in Q30 format) */
    
    int16_t 
        qTheta;     /* Estimated angle (in Q15 or application-specific format) */
    
    int32_t 
        qThetaStateVar;  /* State variable for angle integration (accumulated angle) */
    
}MCAPP_TAMAGAWA_TLOOP_T;
 
/**
 * @brief  Structure for storing error information from the Absolute Encoder status flags.
 *
 * This structure contains individual error/status flags reported by the encoder,
 * allowing easy access to specific fault conditions.
 */
typedef struct
{
    uint8_t
        countingError,            /* Indicates a counting error in the encoder. */
        multiTurnOrBatteryError,  /* Indicates a multi-turn or battery-related error. */
        parityError,              /* Indicates a parity error in the received data. */
        delimiterError,           /* Indicates a delimiter error in the communication frame. */
        crcError;                 /* Indicates a CRC (Cyclic Redundancy Check) error. */
} MCAPP_TAMAGAWA_ENC_SF_T;


/**
 * @brief  Tamagawa Absolute Encoder Interface Data Structure
 *
 * This structure holds all relevant data for estimating position, speed, and angle
 * using a Absolute Encoder in a motor control application. 
 */
typedef struct
{      
    uint8_t
        encState,           /* Current state of the encoder state machine */
        mode,               /* Operating mode of the encoder */
        encReady,           /* Flag indicating if the encoder is ready */
        crcStatus,          /* Status of the last CRC check */
        transmitCount,      /* Counter for transmit attempts */
        transmitEnable,     /* Flag to enable/disable transmission */
        encBitResolution,   /* Encoder bit resolution */
        encoderID;          /* Encoder identification number */    
    
    uint8_t
        dma_uartRx[11],     /* DMA buffer for UART receive data */
        uartTx[4];          /* Buffer for UART transmit data */
    
    int16_t
        delayCounter,       /* Counter for managing communication delays */
        qThetaE,            /* Estimated electrical angle (in Q15) */
        qThetaM;            /* Estimated mechanical angle (in Q15) */
    
    int32_t 
        multiTurnData,          /* Multi-turn counts from the encoder */
        rotationCount,          /* Number of full rotations detected */
        positionCountOut,       /* Output position count */
        homeOffsetCount,        /* Offset count from home position */
        singleTurnPositionCount,   /* Current value of the single turn absolute position count */
        positionCounterValuePrev,   /* Previous value of the single turn absolute position count */    
        CPR;
    
    float 
        speedRPM,               /* Estimated Mechanical speed in RPM */
        speedFilterCoef,        /* Low pass filter coefficient for speed */
        thetaEleRad;            /* Estimated electrical angle in radians */
    
    MCAPP_TAMAGAWA_ENC_SF_T
        encoderError;           /* Structure holding encoder error status flags */
    
    MCAPP_TAMAGAWA_PROTOCOL_T
        tamagawa;               /* Structure for Tamagawa protocol communication */
   
    MCAPP_TAMAGAWA_TLOOP_T tLoop;        /* Tracking loop data structure */      
    
    const MCAPP_MOTOR_T *pMotor; /* Pointer to motor parameters data structure */
    
} MCAPP_TAMAGAWA_ENCODER_T;

// </editor-fold>

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">

/**
 * @brief  Configures the Absolute Encoder Interface parameters. 
 */
void MCAPP_TamagawaEncoder_Config(MCAPP_TAMAGAWA_ENCODER_T *);

/**
* @brief Executes the Tamagawa absolute encoder service routine.
*/
void MCAPP_TamagawaEncoderService(MCAPP_TAMAGAWA_ENCODER_T *);
/**
 * @brief  Initializes the Absolute Encoder Interface state variables.
 */
void MCAPP_TamagawaEncoderInterface_Init(MCAPP_TAMAGAWA_ENCODER_T *);

/**
 * @brief  Executes the Absolute Encoder Interface calculations for position and speed estimation.
 */
void MCAPP_TamagawaEncoderInterfaceStep(MCAPP_TAMAGAWA_ENCODER_T *);

// </editor-fold>

#ifdef __cplusplus  // Provide C++ Compatibility
    }
#endif
#endif      // end of __TAMAGAWA_ENC_INTERFACE_H
