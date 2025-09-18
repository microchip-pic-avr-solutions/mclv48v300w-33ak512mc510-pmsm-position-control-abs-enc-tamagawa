// <editor-fold defaultstate="collapsed" desc="Description/Instruction">
/**
 * @file    tamagawa_protocol.c
 * 
 * @brief   Tamagawa (T-Format) protocol related functions.
 *
 * This file contains functions and definitions for interfacing with
 * Tamagawa absolute encoders using the T-Format protocol.
 *
 * @component Absolute Encoder Protocol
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
#include <string.h>
#include "tamagawa_protocol.h"

// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="STATIC FUNCTIONS ">


// </editor-fold>


/**
* <B> Function: TamagawaGenerateRequest(MCAPP_PROTOCOL_TAMAGAWA_T*, uint8_t*) </B>
*
* @brief  Generates a request message based on the specified Data ID in the 
*         Tamagawa protocol and stores it in the provided buffer
*
* @param  pTamagawa  Pointer to the Tamagawa protocol data structure.
* @param  request    Pointer to the buffer where the generated request message will be stored.
* @return None.
* @example
* <CODE> TamagawaGenerateRequest(&tamagawa, &requestBuffer); </CODE>
*
*/
void TamagawaGenerateRequest(MCAPP_TAMAGAWA_PROTOCOL_T *pTamagawa, uint8_t *request)
{
    switch(pTamagawa->dataId)
    {
        case T_DATA_ID_0:
            *request = 0x02;
            pTamagawa->requestSize = 1;
            pTamagawa->responseSize = 6;
            break;

        case T_DATA_ID_1:
            *request = 0x8A;
            pTamagawa->requestSize = 1;
            pTamagawa->responseSize  = 6;
            break;

        case T_DATA_ID_2:
            *request = 0x92;
            pTamagawa->requestSize = 1;
            pTamagawa->responseSize  = 4;
            break;

        case T_DATA_ID_3:
            *request = 0x1A;
            pTamagawa->requestSize = 1;
            pTamagawa->responseSize = 11;
            break;

        case T_DATA_ID_6:
            *request++ = 0x32;
            *request++ = pTamagawa->requestADF;
            *request++ = pTamagawa->requestEDF;
            *request = CalcCRC(request - 3, 3);
            pTamagawa->requestSize = 4;
            pTamagawa->responseSize = 4;
            break;
            
        case T_DATA_ID_D:
            *request++ = 0xEA;
            *request++ = pTamagawa->requestADF;
            *request = CalcCRC(request - 2, 2);
            pTamagawa->requestSize = 3;
            pTamagawa->responseSize = 4;
            break;
            
        case T_DATA_ID_7:
            *request = 0xBA;
            pTamagawa->requestSize = 1;
            pTamagawa->responseSize = 6;
            break;
            
        case T_DATA_ID_8:
            *request = 0xC2;
            pTamagawa->requestSize = 1;
            pTamagawa->responseSize = 6;
            break;
            
        case T_DATA_ID_C:
            *request = 0x62;
            pTamagawa->requestSize = 1;
            pTamagawa->responseSize = 6;
            break;
            
        default:
            break;
    }
}
  
/**
 * <B> Function: TamagawaExtractResponseData(MCAPP_PROTOCOL_TAMAGAWA_T*, uint8_t*) </B>
 *
 * @brief  Extracts and processes the response data received from the Tamagawa encoder
 *         and updates the corresponding protocol data fields.
 *
 * @param  pTamagawa Pointer to the Tamagawa protocol data structure 
 * @param  receive   Pointer to the buffer containing the received response data.
 *
 * @return uint8_t   Status of CRC check (0 = valid, 1 = CRC error).
 *
 * @example
 * <CODE>
 * uint8_t status = TamagawaExtractResponseData(&tamagawa, receiveBuffer);
 * </CODE>
 */
uint8_t TamagawaExtractResponseData(MCAPP_TAMAGAWA_PROTOCOL_T *pTamagawa, uint8_t *receive)
{
    /* Data_ID      |                | Data Field
       T_DATA_ID_0   Data Readout    CF SF ABS0 ABS1 ABS2 CRC
       T_DATA_ID_1   Data Readout    CF SF ABM0 ABM1 ABM2 CRC
       T_DATA_ID_2   Data Readout    CF SF ENID CRC
       T_DATA_ID_3   Data Readout    CF SF ABS0 ABS1 ABS2 ENID ABM0 ABM1 ABM2 ALMC CRC
       T_DATA_ID_6   EEPROM Write    CF ADF EDF CRC
       T_DATA_ID_D   EEPORM Read     CF ADF EDF CRC
       T_DATA_ID_7   Reset           CF SF ABS0 ABS1 ABS2 CRC
       T_DATA_ID_8   Reset           CF SF ABS0 ABS1 ABS2 CRC
       T_DATA_ID_C   Reset           CF SF ABS0 ABS1 ABS2 CRC
      */ 
    switch(pTamagawa->dataId)
    {
        case T_DATA_ID_0:
            pTamagawa->response.CF = receive[0];
            pTamagawa->response.SF = receive[1];
            pTamagawa->response.ABS = receive[2] | (receive[3] << 8) | (receive[4] << 16);
            pTamagawa->response.CRC = receive[5];
            break;
            
        case T_DATA_ID_1:
            pTamagawa->response.CF = receive[0];
            pTamagawa->response.SF = receive[1];
            pTamagawa->response.ABM = receive[2] | (receive[3] << 8) | (receive[4] << 16);
            pTamagawa->response.CRC = receive[5];
            break;

        case T_DATA_ID_2:
            pTamagawa->response.CF = receive[0];
            pTamagawa->response.SF = receive[1];
            pTamagawa->response.ENID = receive[2];
            pTamagawa->response.CRC = receive[3];
            break;

        case T_DATA_ID_3:
            pTamagawa->response.CF = receive[0];
            pTamagawa->response.SF = receive[1];
            pTamagawa->response.ABS = receive[2] | (receive[3] << 8) | (receive[4] << 16);
            pTamagawa->response.ENID = receive[5];
            pTamagawa->response.ABM = receive[6] | (receive[7] << 8) | (receive[8] << 16);
            pTamagawa->response.ALMC = receive[9];
            pTamagawa->response.CRC = receive[10];
            break;

        case T_DATA_ID_6:
        case T_DATA_ID_D:
            pTamagawa->response.CF = receive[0];
            pTamagawa->response.ADF = receive[1];
            pTamagawa->response.EDF = receive[2];
            pTamagawa->response.CRC = receive[3];
            break;
            
        case T_DATA_ID_7:
        case T_DATA_ID_8:
        case T_DATA_ID_C:
            pTamagawa->response.CF = receive[0];
            pTamagawa->response.SF = receive[1];
            pTamagawa->response.ABS = receive[2] | (receive[3] << 8) | (receive[4] << 16);
            pTamagawa->response.CRC = receive[5];
            break;
            
        default:
            break;
    }
    
    if(pTamagawa->response.CRC == CalcCRC(receive, (pTamagawa->responseSize-1)))
    {
        return RECEIVE_ERROR_NONE;
    }
    else
    {
        return RECEIVE_ERROR_CRC;
    }
    
}


/**
 * @brief  Calculates the CRC for the given data buffer using the polynomial 
 * G(x) = x^8 + 1.
 *
 * @param  data Pointer to the input data buffer.
 * @param  len  Length of the data buffer in bytes.
 *
 * @return uint8_t  Calculated CRC value.
 *
 * @note  The polynomial used for CRC calculation may vary depending on the 
 * encoder specifications. Update this implementation if a different 
 * CRC polynomial is required by the target encoder.
 * 
 * @example
 * <CODE> uint8_t crc = CalcCRC(&buffer, length);</CODE>
 */

uint8_t CalcCRC(const uint8_t *data, uint8_t len) 
{
    /* CRC code G(X) = X^8 + 1 */
    uint8_t crc = 0x00;  // initial value 
    while (len--) 
    {
        crc ^= *data++; // XOR of all bytes
    }
    
    return crc;                   
}

