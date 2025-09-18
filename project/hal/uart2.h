// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file uart2.h
 *
 * @brief This header file lists the functions and definitions - to configure 
 * and enable UART2 Module for X2C Scope Communication
 * 
 * Definitions in this file are for dsPIC33AK512MC510
 *
 * Component: UART2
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

#ifndef __UART2_H
#define __UART2_H

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

// </editor-fold>

#ifdef __cplusplus  // Provide C++ Compatability
    extern "C" {
#endif

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">
        
/*  UART2_Initialize(void);
 * Enables and initializes UART2 with a default configuration:
 * - Continues module operation in Idle mode
 * - IrDA encoder and decoder are disabled
 * - UxRTS pin is in Flow Control mode
 * - UxTX and UxRX pins are enabled and used; UxCTS and UxRTS/BCLKx pins are
 *   controlled by PORT latches
 * - No wake-up is enabled
 * - Loop back mode is disabled
 * - Baud rate measurement is disabled
 * - UxRX Idle state is '1'
 * - BRG generates 16 clocks per bit period (16x baud clock, Standard mode)
 * - 8-bit data, no parity
 * - One Stop bit.
 * This function does not configure the baud rate for UART2, however, it does
 * clear interrupt flags and disable interrupts for UART2 before initializing.
 * Summary: Enables and initializes UART2 with a default configuration.
 */        
extern void UART2_Initialize(void);

/* UART2_InterruptTransmitFlagClear();
 * Section: Driver Interface
 * Clears UART2 transmit interrupt request flag.
 * Summary: Clears UART2 transmit interrupt request flag.
 */
inline static void UART2_InterruptTransmitFlagClear(void) {_U2TXIF = 0; }

/* UART2_InterruptReceiveFlagClear();
 * Clears UART2 receive interrupt request flag.
 * Summary: Clears UART2 receive interrupt request flag.
 */
inline static void UART2_InterruptReceiveFlagClear(void) {_U2RXIF = 0; }

/* UART2_InterruptTransmitEnable();
 * Enables UART2 transmit interrupt.
 * Summary: Enables UART2 transmit interrupt.
 */
inline static void UART2_InterruptTransmitEnable(void) {_U2TXIE = 1; }

/* UART2_InterruptTransmitDisable();
 * Disables UART2 transmit interrupt.
 * Summary: Disables UART2 transmit interrupt.
 */
inline static void UART2_InterruptTransmitDisable(void) {_U2TXIE = 0; }

/* UART2_InterruptReceiveEnable();
 * Enables UART2 receive interrupt.
 * Summary: Enables UART2 receive interrupt.
 */
inline static void UART2_InterruptReceiveEnable(void) {_U2RXIE = 1; }

/* UART2_InterruptReceiveDisable();
 * Disables UART2 receive interrupt.
 * Summary: Disables UART2 receive interrupt
 */
inline static void UART2_InterruptReceiveDisable(void) {_U2RXIE = 0; }

/* UART2_SpeedModeStandard();
 * Configures UART2 module to operate in standard baud rate mode 
 *(i.e. 16x baud clock). 
 * Baud Rate = FREQ_UART_CLK (BCLKSEL)/ (16*(BRG +1))
 */
inline static void UART2_SpeedModeStandard(void) {U2CONbits.BRGS = 0; }

/* UART2_SpeedModeHighSpeed();
 * Configures UART2 module to operate in High-speed baud rate mode 
 * (i.e. 4x baud clock).
 * Baud Rate = FREQ_UART_CLK (BCLKSEL) / (4*(BRG +1))
 */
inline static void UART2_SpeedModeHighSpeed(void) {U2CONbits.BRGS = 1; }

/* UART2_BaudRateDividerSet(500);
 * Configures the baud rate divider for UART2 module.
 * Baud Rate = FREQ_UART_CLK (BCLKSEL)/ (16*(BRG +1)),if BRGH = 0, BCLKMOD = 0
 * Baud Rate = FREQ_UART_CLK (BCLKSEL)/ (4*(BRG +1)),if BRGH = 0, BCLKMOD = 0
 */
inline static void UART2_BaudRateDividerSet(uint32_t baudRateDivider)
{
    U2BRG = baudRateDivider;
}

/* UART2_ModuleDisable();
 * Disables UART2 module.
 * Summary: Disables UART2 module.
 */
inline static void UART2_ModuleDisable(void) 
{
    U2CONbits.ON = 0;
}

/* UART2_ModuleEnable();
 * Enables UART2 module.
 * Summary: Enables UART2 module.
 */
inline static void UART2_ModuleEnable(void) 
{
    U2CONbits.ON = 1;
}

/* UART2_TransmitModeEnable();
 * Enables UART2 module transmit mode.
 */
inline static void UART2_TransmitModeEnable(void) {U2CONbits.TXEN = 1; }

/* UART2_TransmitModeDisable();
 * Disables UART2 module transmit mode.
 */
inline static void UART2_TransmitModeDisable(void) {U2CONbits.TXEN= 0; }

/* UART2_IsReceiveBufferDataReady();
 * Gets the status of UART2 Receive Buffer Data Available flag
 * @return status of UART2 Receive Buffer Data Available flag; 
 * 1 = Receive buffer has data, 0 = Receive buffer is empty 
 */
inline static bool UART2_IsReceiveBufferDataReady(void)
{
    return(!U2STATbits.RXBE) ;
}

/* UART2_IsReceiveBufferOverFlowDetected();
 * Gets the status of UART2 Receive Buffer Overrun Error Status flag
 * @return status of UART2 Receive Buffer Overrun Error Status flag; 
 * 1 = Receive buffer has overflowed, 0 = Receive buffer has not overflowed
 */
inline static bool UART2_IsReceiveBufferOverFlowDetected(void)
{
    return(U2STATbits.RXFOIF) ;
}

/* UART2_IsFrameErrorDetected();
 * Gets the status of UART2 Framing Error Status flag
 * @return status of UART2 Framing Error Status flag; 
 * 1 = Framing error has been detected for the character at the top of 
 *     the receive FIFO
 * 0 = Framing error has not been detected
 */
inline static bool UART2_IsFrameErrorDetected(void)
{
    return(U2STATbits.FERIF) ;
}

/* UART2_IsParityErrorDetected();
 * Gets the status of UART2 Parity Error Status flag
 * @return status of UART2 Parity Error Status flag; 
 * 1 = Parity error has been detected for the character 
 *     at the top of the receive FIFO
 * 0 = Parity error has not been detected
 */
inline static bool UART2_IsParityErrorDetected(void)
{
    return(U2STATbits.PERIF) ;
}

/* UART2_IsReceiverIdle();
 * Gets the status of UART2 Receiver is Idle Status Flag
 * @return status of UART2 Receiver is Idle Status flag; 
 * 1 = Receiver is Idle
 * 0 = Receiver is Active
 */
inline static bool UART2_IsReceiverIdle(void)
{
    return(U2STATbits.RCIDL) ;
}

/* UART2_IsTransmissionComplete();
 * Gets the status of UART2 Transmit Shift Register Empty Status Flag
 * @return status of UART2 Transmit Shift Register Empty Status flag; 
 * 1 = Transmit Shift Register is empty and transmit buffer is empty
 * 0 = Transmit Shift Register is not empty, a transmission is in progress 
 *     or queued
 */
inline static bool UART2_IsTransmissionComplete(void)
{
    return(U2STATbits.TXBE) ;
}

/* UART2_StatusBufferFullTransmitGet();
 * Gets the status of UART2 transmit buffer full flag
 * @return status of UART2 transmit buffer full flag; 1 = Transmit buffer is
 *  full, 0 = Transmit buffer is not full
 */
inline static bool UART2_StatusBufferFullTransmitGet(void)
{
    return U2STATbits.TXBF;
}

/* UART2_StatusGet();
 * Gets the transmitter and receiver status of UART2. The returned status may
 * contain a value with more than one of the bits specified in the
 * UART2_STATUS enumeration set. The caller should perform an "AND" with the
 * bit of interest and verify if the result is non-zero to verify the 
 * desired status bit.
 * @return UART2_STATUS value describing the current status of the transfer.
 */
inline static uint16_t UART2_StatusGet(void)
{
    return U2STAT;
}

/* UART2_ReceiveBufferOverrunErrorFlagClear();
 * Clears the Receive Buffer Overrun Error Status bit for UART2. If this bit
 * was previously set, then calling this function will reset the receiver buffer
 * and the U2RSR to an empty state.
 */
inline static void UART2_ReceiveBufferOverrunErrorFlagClear(void)
{
    U2STATbits.RXFOIF = 0;
}

/* UART2_DataWrite(txdata);
 * Writes a 16-bit data word to UART2 transmit register.
 * @param data data to be transmitted on UART2
 */
inline static void UART2_DataWrite(uint32_t data)
{
    U2TXBbits.TXB =(uint8_t)data;
}

/* UART2_DataRead();
 * Reads a 16-bit data word from the UART2 receive register.
 * @return data read from the UART2 receive register
 */
inline static uint16_t UART2_DataRead(void)
{
    return U2RXB;
}

/**
 * Sets the priority level for UART2 Rx interrupt.
 * @param priorityValue desired priority level between 0 and 7
 * @example
 * <code>
 * UART2_TxInterruptPrioritySet(5);
 * </code>
 */
inline static void UART2_RxInterruptPrioritySet(uint16_t priorityValue)
{
    _U2RXIP = 0x7&priorityValue;
}

/** UART2_RxInterruptSelectBitsSet(value)
 * Sets the UART Receive Interrupt Select bits.
 * 111 Triggers receive interrupt when there are eight words in the buffer; RX buffer is full.
 * . . .
 * 001 Triggers receive interrupt when there are two words or more in the buffer.
 * 000 Triggers receive interrupt when there is one word or more in the buffer.
 */
inline static void UART2_RxInterruptSelectBitsSet(uint8_t value)
{
    U2STATbits.RXWM = value;
}

/* UART2_IsTxDone();
 * Gets the status of UART2 Transmit buffer and Transmit Shift Register Empty Status Flag
 * 1 = Transmit Shift Register is empty and transmit buffer is empty
 * 0 = Transmit Shift Register or transmit buffer is not empty
 */
inline static bool UART2_IsTxDone(void)
{
    return (bool)(U2STATbits.TXMTIF && U2STATbits.TXBE);
}


/* UART2_Read();
 * Perform UART2 read process .
 * @return status
 */
uint8_t UART2_Read(uint8_t *Character);

/* UART2_Write();
 * Perform UART2 write process .
 * @return status
 */
uint8_t UART2_Write(uint8_t data);


/* UART2_ReceiveEnable();
 * Enables UART2 receive.
 * @return none
 */
void UART2_ReceiveEnable(void);

// </editor-fold>

#ifdef __cplusplus  // Provide C++ Compatibility
    }
#endif
    
#endif      // end of __UART2_H
    