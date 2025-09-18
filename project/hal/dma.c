// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file dma.c
 *
 * @brief This module configures and enables the Direct Memory Access (DMA) Controller
 * 
 * Definitions in this file are for dsPIC33AK512MC510
 *
 * Component: DMA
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

#include <xc.h>
#include"dma.h"

// </editor-fold>

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">


void InitializeDMA(void)
{
    DMACONbits.ON = 1; // Enable DMA 
    
    /* Initialize DMA0 */
    DMA0CHbits.RETEN = 0;
    DMA0CHbits.CHEN = 0;
    DMA0SRC = (uint32_t)&U2RXB;
    
    DMA0CHbits.RELOADS = 1;// Reload source
    DMA0CHbits.RELOADD = 1;// Reload destination
    
    DMA0CNT = 11;// Transmit 16 words
    DMA0CHbits.SIZE = 0; //One byte word is transferred at a time.
    
    /* Transfer Mode Selection bits
     *  11  Repeated Continuous
     *  10  Continuous
     *  01  Repeated One-Shot
     *  00  One-Shot       */
    DMA0CHbits.TRMODE = 1;// repeated one-shot
    
    DMA0CHbits.SAMODE = 0;// Source address is not incremented
    DMA0CHbits.DAMODE = 1;// Destination address is incremented
    
    DMA0SELbits.CHSEL = 0x11; //U2RX - UART2 Receiver
    
    DMA0CHbits.CHEN = 1;// Enable channel 0
    /* Enable trigger source */
    
    DMA0CHbits.DONEEN = 1;
    DMA0CHbits.HALFEN = 0;
    _DMA0IF = 0;
    _DMA0IE = 0;
    _DMA0IP = 7;

}

void DMA0_ConfigAddress(uint8_t * address, uint8_t size)
{
    DMA0DST = (uint32_t)address;
    
    DMALOW = (uint32_t)address ;
    DMAHIGH = (uint32_t)(address + size);
}

void DMA0_SetCount(uint32_t count)
{
    DMA0CNT = count;
}


// </editor-fold>


