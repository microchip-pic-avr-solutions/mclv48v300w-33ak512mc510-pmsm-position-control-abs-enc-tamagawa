// <editor-fold defaultstate="collapsed" desc="Description/Instruction">
/**
 * @file tamagawa_protocol.h
 *
 * @brief Function prototypes, data structures, and definitions for Tamagawa (T-Format) protocol.
 * 
 * This header file declares the functions and types required for 
 * Tamagawa (T-Format) protocol.
 *
 * Component: Absolute Encoder Protocol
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

#ifndef __TAMAGAWA_PROTOCOL_H
#define __TAMAGAWA_PROTOCOL_H

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <stdint.h>
#include <stdbool.h>

#include "uart2.h"
#include "measure.h"
#include "motor_types.h"
#include "util.h"

#include "mc1_user_params.h"   
// </editor-fold>

#ifdef __cplusplus  // Provide C++ Compatability
    extern "C" {
#endif

// <editor-fold defaultstate="expanded" desc="Definitions ">
            
// Define bit masks for Status field error/alarm
#define ENC_ERR_COUNTING               (1 << 4)   // Bit 4 ea0
#define ENC_ERR_MULTITURN_OR_BATTERY   (1 << 5)   // Bit 5 ea1
#define ALARM_PARITY_ERROR             (1 << 6)   // Bit 6 ca0
#define ALARM_DELIMITER_ERROR          (1 << 7)   // Bit 7 ca1
        
// Define bit masks for ALMC encoder error
#define ALMC_OVER_SPEED              (1 << 0)   // Bit d70
#define ALMC_FULL_ABSOLUTE_STATUS    (1 << 1)   // Bit d71
#define ALMC_COUNTING_ERROR          (1 << 2)   // Bit d72
#define ALMC_COUNTER_OVERFLOW        (1 << 3)   // Bit d73
#define ALMC_MULTITURN_ERROR         (1 << 5)   // Bit d75
#define ALMC_BATTERY_ERROR           (1 << 6)   // Bit d76
#define ALMC_BATTERY_ALARM           (1 << 7)   // Bit d77   
     
/* EEPROM access definitions */        
#define TAMAGAWA_ADF  0x7E  /* EEPROM Address Field */
#define TAMAGAWA_EDF  0x05  /* EEPROM Data Field */
// </editor-fold>        
   
// <editor-fold defaultstate="expanded" desc="ENUMERATED CONSTANTS ">

/**
 * @brief  Enumeration of Tamagawa protocol Data IDs.
 *
 * Defines the various Data ID codes used in Tamagawa protocol communication
 */
typedef enum
{
    T_DATA_ID_0  = 1, //Data Readout - Absolute data in one revolution (ABS) 
    T_DATA_ID_1  = 2, //Data Readout - Multiturn data (ABM) 
    T_DATA_ID_2  = 3, //Data Readout - Encoder ID
    T_DATA_ID_3  = 4, //Data Readout - ABS + ABM + ALMC
    T_DATA_ID_6  = 5, //Write to EEPROM
    T_DATA_ID_D  = 6, //Readout from EEPROM              
    T_DATA_ID_7  = 7, //Reset all Error
    T_DATA_ID_8  = 8, //Reset of one revolution data       
    T_DATA_ID_C  = 9, //Reset of multi-turn data and all error
            
} TAMAGAWA_DATA_ID_T;

/**
 * @brief  Enumeration of Tamagawa protocol receive error codes.
 *
 */
typedef enum
{
    RECEIVE_ERROR_NONE = 0, //No error
    RECEIVE_ERROR_CRC  = 1, //CRC Error 

} TAMAGAWA_RECEIVE_ERROR_T;


/**
 * @brief  Structure representing the received data from the Tamagawa interface.
 *
 * This structure holds all relevant fields received from a Tamagawa encoder,
 * including control and status information, encoder identification, alarm/error
 * status, EEPROM fields, CRC for data integrity, and absolute position data.
 */
typedef struct
{
    uint8_t  
        CF,    /* Control Frame field. Indicates Data-ID code information. */
        SF,    /* Status Frame field. Provides encoder status flags. */
        ENID,  /* Encoder ID field. Identifies the encoder device. */
        ALMC,  /* ALMC Encoder error. Reports encoder alarm/error conditions. */
        ADF,   /* EEPROM Address Field */
        EDF,   /* EEPROM Data Field */
        CRC;   /* Cyclic Redundancy Check for validating received data. */

    uint32_t
        ABS,   /* Single Turn Absolute position data. */
        ABM;   /* Multi-turn position data */

} TAMAGAWA_RESPONSE_T;

/**
 * @brief  Structure for managing Tamagawa protocol communication.
 *
 * This structure contains parameters for forming requests and handling responses
 * in the Tamagawa protocol.
 */
typedef struct
{
    uint8_t
        dataId,        /* Data ID for the current request. */
        requestSize,   /* Size of the request message. */
        responseSize,  /* Expected size of the response message. */
        requestADF,    /* EEPROM Address Field for the request. */
        requestEDF;    /* EEPROM Data Field for the request. */

    TAMAGAWA_RESPONSE_T
        response;      /* Latest response data received from the encoder. */  
    
} MCAPP_TAMAGAWA_PROTOCOL_T;

  
// </editor-fold>        
        
// <editor-fold defaultstate="collapsed" desc="TYPE DEFINITIONS ">


// </editor-fold>

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">

void TamagawaGenerateRequest(MCAPP_TAMAGAWA_PROTOCOL_T *, uint8_t *);
uint8_t TamagawaExtractResponseData(MCAPP_TAMAGAWA_PROTOCOL_T *, uint8_t *);

uint8_t ALMC_ErrorStatus(const uint8_t ); 

uint8_t CalcCRC(const uint8_t *, uint8_t);

// </editor-fold>

#ifdef __cplusplus  // Provide C++ Compatibility
    }
#endif
#endif      // end of __TAMAGAWA_PROTOCOL_H
