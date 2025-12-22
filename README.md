<picture>
    <source media="(prefers-color-scheme: dark)" srcset="images/microchip_logo_white_red.png">
    <source media="(prefers-color-scheme: light)" srcset="images/microchip_logo_black_red.png">
    <img alt="Microchip Logo." src="images/microchip_logo_black_red.png">
</picture>

## Position Control FOC for PMSM with Tamagawa Absolute Encoder Protocol: MCLV-48V-300W and dsPIC33AK512MC510 Motor Control DIM


## 1. INTRODUCTION
This document describes the setup requirements  for performing position control of a Permanent Magnet Synchronous Motor (PMSM) with Tamagawa Absolute Encoder Protocol on the hardware platform [EV18H47A](https://www.microchip.com/en-us/development-tool/ev18h47a) "MCLV-48V-300W Development Board"  and [EV67N21A](https://www.microchip.com/en-us/development-tool/ev67n21a) "dsPIC33AK512MC510 Motor Control Dual In-line Module (DIM)".

Refer to the [Appendix: Tamagawa Protocol](#tamagawa-protocol) for the protocol description. For more details about Position Control of PMSMs, refer to the product brief document: “Position Control of Permanent Magnet Synchronous Motors” [DS70005608A].

Enhance your embedded applications with Microchip's high-performance [dsPIC® Digital Signal Controllers (DSCs)](https://www.microchip.com/en-us/products/microcontrollers-and-microprocessors/dspic-dscs). Visit our [Motor Control and Drive page](https://www.microchip.com/en-us/solutions/technologies/motor-control-and-drive) to stay updated on the latest motor control solutions from Microchip.
</br>

## 2. SUGGESTED DEMONSTRATION REQUIREMENTS

### 2.1 Motor Control Application Firmware Required for the Demonstration

To clone or download this application firmware on GitHub, 
- Navigate to the [main page of this repository](https://github.com/microchip-pic-avr-solutions/mclv48v300w-33ak512mc510-pmsm-position-control-abs-enc-tamagawa) and 
- On the tab **<> Code**, above the list of files in the right-hand corner, click Code, then from the menu, click **Download ZIP** or copy the repository URL to **clone.**
> **Note:** </br>
>In this document, hereinafter this firmware package is referred as **firmware.**
### 2.2 Software Tools Used for Testing the firmware

- MPLAB® X IDE **v6.25** 
- Device Family Pack (DFP): **dsPIC33AK-MC_DFP v1.4.172**
- Curiosity/Starter Kits Tool Pack : **PKOB4_TP v1.22.1668**
- MPLAB® XC-DSC Compiler **v3.30**
- MPLAB® X IDE Plugin: **X2C-Scope v1.7.0** 
> **Note:** </br>
>The software used for testing the firmware prior to release is listed above. It is recommended to use these or later versions of the tool for building the firmware. All previous versions of Device Family Packs (DFP) and Tool Packs can be downloaded from [Microchip Packs Repository.](https://packs.download.microchip.com/)
### 2.3 Hardware Tools Required for the Demonstration
- MCLV-48V-300W Development Board [(EV18H47A)](https://www.microchip.com/en-us/development-tool/ev18h47a)
- dsPIC33AK512MC510 Motor Control Dual In-line Module [(EV67N21A)](https://www.microchip.com/en-us/development-tool/ev67n21a)
- 24V Power Supply [(AC002013)](https://www.microchipdirect.com/dev-tools/AC002013)
- 24V 3-Phase Leadshine Servo Motor [(ELVM6020V24EH-M17-HD)](https://www.leadshine.com/product-detail/ELVM6020V24EH-M17-HD.html)
     - Encoder Cable: [CABLE-BMAD1M5-223](https://www.leadshine.com/product-detail/CABLE-BMAD1M5-223%20(PJ)%20ROHS.html)
     - Brake Cable: [CABLE-SCD1M5-113](https://www.leadshine.com/product-detail/servo-motor/servo/CABLE-SCD1M5-113.html)
     - Motor Power Cable: [CABLE-RZD1M5-143](https://www.leadshine.com/product-detail/servo-motor/servo/CABLE-RZD1M5-143.html)
 - RS-485 Transceiver ADM485  

> **Note:** </br>
> Items [(EV18H47A)](https://www.microchip.com/en-us/development-tool/ev18h47a), [(EV67N21A)](https://www.microchip.com/en-us/development-tool/ev67n21a) and [(AC002013)](https://www.microchipdirect.com/dev-tools/AC002013) are available at [microchip DIRECT](https://www.microchipdirect.com/)

</br>

## 3. HARDWARE SETUP
This section describes the hardware setup required for the demonstration.
> **Note:** </br>
>In this document, hereinafter the MCLV-48V-300W Development Board is referred as **development board**.

1. Motor currents are amplified on the MCLV-48V-300W development board; it can also be amplified by the amplifiers internal to the dsPIC33AK512MC510 on the DIM. The firmware and DIM are configured to sample and convert internal amplifier outputs (**'internal op-amp configuration'**) by default to measure the motor currents needed to implement FOC. **Table-1** summarizes the resistors to be populated and removed to convert the DIM from **‘internal op-amp configuration’** to **‘external op-amp configuration’** or vice versa.

     <p align="left" >
     <img  src="images/Tableopamp.png" width="550"></p>

2. Insert the **dsPIC33AK512MC510 Motor Control DIM** into the DIM Interface **connector J8** on the development board. Make sure the DIM is placed correctly and oriented before going ahead.

     <p align="left" >
     <img  src="images/dimconnected.jpg" width="400"></p>


3. Connect the 3-phase wires from the motor to PHC, PHB, and PHA of the **connector J4**, provided on the development board as mentioned in the below table.

    | Development Board||Leadshine 24V Motor |
    | :--------:| :-----------:|:--:|
    |           |[CABLE-RZD1M5-143](https://www.leadshine.com/product-detail/servo-motor/servo/CABLE-RZD1M5-143.html) (Color) | Power Connector  |
    | PHA   | Red   | Pin 1 (U) |
    | PHB   | White | Pin 2 (V) |
    | PHC   | Black | Pin 3 (W) |

     <p align="left" >
      <img  src="images/motorconnection.jpg" width="300"></p>

4. The ELVM6020V24EH-M17-HD Leadshine Servo Motor is equipped with a power-off brake. Connect the brake terminals to a 24 V DC supply to disengage the brake.
     <p align="left" >
      <img  src="images/brake_cable.jpg" width="300"></p>
5. Interface the encoder signals from the motor to the XPRO2 (**J13**) pins on the Development Board through an RS485 transceiver (ADM485), as shown in the table below. </p>
    Development Board to ADM485 Connections

    |Development Board|ADM485 Pin|
    |:---|:-----------------|
    |+5V|	Vcc|
    |GND| GND| 
    |XPRO2 Pin-12 (UART-TX)	| DI	|
    |XPRO2 Pin-11 (UART-RX) | RO |	
    |XPRO2 Pin-5 (Enable)| <span style="text-decoration:overline;">RE</span> DE |	

     Encoder Signal Connections

     | Encoder | |  Connection |
     |:----------:|:----------|:----------|
     | Signal  |[CABLE-BMAD1M5-223](https://www.leadshine.com/product-detail/CABLE-BMAD1M5-223%20(PJ)%20ROHS.html) (Color, Pin) | |
     |SD+| Blue (Pin 4) |ADM485 Driver Output A|
     |SD-| Blue-Black (Pin 5) | ADM485 Driver Output B |
     |VCC	|Black (Pin 2)|Power Supply 5V|
     |GND |Black-White (Pin 3)|Power Supply Ground |
     |BAT+ |Red (Pin 6) |External Battery +ve (3.7V)|
     |BAT- |Red-White (Pin 7)|External batery -ve|

     > **Note:**  Battery connection is required only for operating in multi-turn absolute data mode.
     </br>

     <p align="left" >
          <img  src="images/T_hardware_interface.png" width="550"></p>
 
6. Dynamic Brake Circuit - 
     This step is required only if braking functionality is needed. By default, the brake circuit components are not populated on the development board.
     - Populate the following components on the development board: Brake switch Q11 (SUM60020E-GE3), Resistor -R220, Diode- D26, Diode- D27, and the brake resistor terminal connectors (TP42, TP43).
     - Connect an external brake resistor between terminals TP42 and TP43.   
      <p align="left">
      <img  src="images/brake_populate.png" width="500"></p>
      
      > **Note:**  Refer to MCLV-48V-300W Development Board User’s Guide [(DS50003297)](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/UserGuides/Motor-Control-Low-Voltage-48V-300W-Inverter-Board-Users-Guide-DS50003297.pdf) for brake circuit schematic.

7. Plug the 24V power supply to **connector J1** on the development board. Alternatively, the development board can also be powered through **connector J3**.
      <p align="left">
      <img  src="images/mclvpower.jpg" width="300"></p>
 

 8. The board has an onboard programmer **PICkit™ On Board (PKoBv4)** , which can be used for programming or debugging the microcontroller or dsPIC DSC on the DIM. To use the onboard programmer, connect a micro-USB cable between the Host PC and **connector J16** on the development board.
      <p align="left">
     <img  src="images/mclvpkob4.jpg" width="300"></p>

     Alternatively, connect the Microchip programmer/debugger MPLAB® PICkit™ 5 In-Circuit Debugger[(PG164150)](https://www.microchip.com/en-us/development-tool/pg164150) between the Host PC used for programming the device and the **ICSP header J9** on the development board (as shown). Ensure that PICkit 5 is oriented correctly before proceeding.
      <p align="left">
       <img  src="images/mclvprogramming.PNG" width="300"></p>
       
 </br>

## 4. SOFTWARE SETUP AND RUN
### 4.1 Setup: MPLAB X IDE and MPLAB XC-DSC Compiler
Install **MPLAB X IDE** and **MPLAB XC-DSC Compiler** versions that support the device **dsPIC33AK512MC510** and **PKoBv4.** The MPLAB X IDE, MPLAB XC-DSC Compiler, and X2C-Scope plug-in used for testing the firmware are mentioned in the [Motor Control Application Firmware Required for the Demonstration](#21-motor-control-application-firmware-required-for-the-demonstration) section. 

To get help on  

- MPLAB X IDE installation, refer [link](https://microchipdeveloper.com/mplabx:installation)
- MPLAB XC-DSC Compiler installation steps, refer [link](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/xc-dsc/install/)

If MPLAB IDE v8 or earlier is already installed on your computer, then run the MPLAB driver switcher (Installed when MPLAB®X IDE is installed) to switch from MPLAB IDE v8 drivers to MPLAB X IDE drivers. If you have Windows 8 or 10, you must run the MPLAB driver switcher in **Administrator Mode**. To run the Device Driver Switcher GUI application as administrator, right-click on the executable (or desktop icon) and select **Run as Administrator**. For more details, refer to the MPLAB X IDE help topic **“Before You Begin: Install the USB Device Drivers (For Hardware Tools): USB Driver Installation for Windows Operating Systems.”**

### 4.2 Setup: X2C-SCOPE
X2C-Scope is a MPLAB X IDE plugin that allows developers to interact with an application while it runs. X2C-Scope enables you to read, write, and plot global variables (for motor control) in real-time. It communicates with the target using the UART. To use X2C-Scope, the plugin must be installed. To set up and use X2C-Scope, refer to the instructions provided on the [web page](https://x2cscope.github.io/docs/MPLABX_Plugin.html).

## 5.  BASIC DEMONSTRATION
### 5.1 Firmware Description
The firmware version needed for the demonstration is mentioned in the section [Motor Control Application Firmware Required for the Demonstration](#21-motor-control-application-firmware-required-for-the-demonstration) section. This firmware is implemented to work on Microchip’s Digital signal controller (dsPIC® DSC) **dsPIC33AK512MC510**. For more information, see the **dsPIC33AK512MPS512 Family datasheet [(DS70005591)](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/DataSheets/dsPIC33AK512MPS512-Family-Data-Sheet-DS70005591.pdf)**.

The Motor Control Demo application uses a push button to start or stop the motor and a potentiometer to vary the position of the motor. This Motor Control Demo Application configures and uses peripherals like PWM, ADC, UART, OP-AMP, DMA, CMP, DAC etc. For more details, refer to the Microchip product brief document "Position Control of Permanent Magnet Synchronous Motors [DS70005608A]".

> **Note:**</br>
> The project may not build correctly in Windows OS if the Maximum path length of any source file in the project is more than 260 characters. In case the absolute path exceeds or nears the maximum length, do any (or both) of the following:
> - Shorten the directory name containing the firmware used in this demonstration. If you renamed the directory, consider the new name while reading the instructions provided in the upcoming sections of the document.
> - Place firmware in a location such that the total path length of each file included in the projects does not exceed the Maximum Path length specified. </br>
> Refer to MPLAB X IDE help topic **“Path, File, and Folder Name Restrictions”** for details. 

### 5.2 Basic Demonstration
Follow the below instructions, step by step, to set up and run the motor control demo application:

1. Start **MPLAB X IDE** and open the project **pmsm.X (File > Open Project)** with device selection **dsPIC33AK512MC510.**  
    <p align="left">
       <img  src="images/idedeviceselection.png" width="600"></p>
  

2. Set the project **pmsm.X** as the main project by right-clicking on the project name and selecting **Set as Main Project** as shown. The project **pmsm.X** will then appear in **bold.**
    <p align="left">
     <img  src="images/ideprojectsetup.png" width="270"></p>
 

	
3. Open <code>**mc1_user_params.h**</code>  (**pmsm.X > Header Files**) in the project **pmsm.X.**  

     - Firmware is configured to run with Leadshine Servo Motor [(ELVM6020V24EH-M17-HD)](https://www.leadshine.com/product-detail/ELVM6020V24EH-M17-HD.html)  by default.  
          <p align="left"> <img  src="images/motor_selection.png" width="600"></p>

     - Ensure that the macro <code>**INTERNAL_OPAMP_CONFIG**</code> is defined to utilize internal amplifiers for current amplification.
          <p align="left"> <img  src="images/def_int_opamp_config.png" width="220"></p>
 
     - Ensure that the macro <code>**CONTROL_MODE**</code> is set to <code>**1**</code> for position control mode.
          <p align="left"> <img  src="images/control_mode_position.png" width="350"></p>

     - The macro <code>**ENCODER_OPERATION_MODE**</code> selects the encoder operation mode: 
         - 1 = Single-Turn Absolute mode: Single-turn absolute position measurement (default operation).
         - 2 = Multi-turn mode: Multi-turn position measurement (requires battery connection). On first use after connecting the battery, a Reset Error operation (<code>ENCODER_OPERATION_MODE</code> = 3) must be performed to clear the Battery Error flag.
         - 3 = Reset all error operation: Clears all the encoder error flags.
          <p align="left"> <img  src="images/def_encoder_mode.png" width="250"></p>

     - The macro <code>**POSITION_COMMAND_MODE**</code> selects the position input mode: set to <code>**1**</code>(default)  for repeat mode where the target toggles between <code>**START_POSITION**</code> and <code>**END_POSITION**</code>, or set to <code>**0**</code> for continuous tracking via potentiometer. 
          <p align="left"> <img  src="images/position_cmd_mode.png" width="560"></p>

     - The macro <code>**MOTION_PROFILE**</code> defines the motion trajectory shape: Set to <code><b>1</b></code> for a flat profile (step response, typically used for PID tuning), <code>**2**</code> for a Ramp (first-order motion profile), <code>**3**</code> for a Trapezoidal (second-order  motion profile), or <code>**4**</code> (default) for an S-Curve (third-order, jerk-limited motion profile).
               <p align="left"> <img  src="images/motion_profile_select.png" width="560"></p>

4. Open <code>**braking.h**</code> (**pmsm.X > Header Files > motion_control**) in the project **pmsm.X.**  
     - Define <code>**ENABLE_DYNAMIC_BRAKING**</code>  to enable brake PWM control when the DC link voltage exceeds the specified limit. Undefine <code>**ENABLE_DYNAMIC_BRAKING**</code> to disable brake PWM functionality.
          <p align="left"> <img  src="images/undef_braking.png" width="300"></p>

     > **Note:** The brake circuit in MCLV-48V-300W Development Board is not populated by default. Refer to **Point 6** in the [Hardware Setup](#3-hardware-setup) section for details on the required hardware configuration.

> **Note**: Feedforward control can be optionally enabled by defining the macros <code>SPEED_LOOP_FEEDFORWARD</code> in <code>CURRENT_LOOP_FEEDFORWARD</code> in  **foc.c** (pmsm.X > Source Files > foc) to improve speed-loop and current-loop tracking performance.

5. Right-click on the project **pmsm.X** and select **Properties** to open its **Project Properties** Dialog. Click the **Conf:[default]** category to reveal the general project configuration information. The development tools used for testing the firmware are listed in section [2.2 Software Tools Used for Testing the firmware.](#22-software-tools-used-for-testing-the-firmware)

     In the **Conf:[default]** category window: 
     - Ensure the selected **Device** is **dsPIC33AK512MC510.**
     - Select the **Connected Hardware Tool** to be used for programming and debugging. 
     - Select the specific Device Family Pack (DFP) from the available list of **Packs.** In this case, **dsPIC33AK-MC_DFP v1.4.172** is selected. 
     - Select the specific **Compiler Toolchain** from the available list of **XC-DSC** compilers. 
     In this case, **XC-DSC(v3.30)** is selected.
     - After selecting Hardware Tool and Compiler Toolchain, Device Pack, click the button **Apply**

     Please ensure that the selected MPLAB® XC-DSC Compiler and Device Pack support the device configured in the firmware

     <p align="left">
     <img  src="images/projectpropertiessettings.png" width="500"></p>

6. Ensure that the checkbox **Load symbols when programming or building for production (slows process)** is checked under the **Loading** category of the **Project Properties** window.       
        
      <p align="left">
      <img  src="images/loadvariables.png" width="500"></p>

     Also, go to **Tools > Options** , and
           
      <p align="left">
      <img  src="images/tools_options.png" width="400"></p>
      
    Open the  **Embedded > Generic Settings** tab and ensure that the **ELF debug session symbol load methodology (MIPS/ARM)** is selected as **Pre-procesed (Legacy)** from the drop down.
           
      <p align="left">
      <img  src="images/embedded_legacy.png" width="500"></p>
7. To build the project (in this case, **pmsm.X**) and program the device dsPIC33AK512MC510, click **Make and Program Device Main project** on the toolbar
    <p align="left">
    <img  src="images/deviceprogramming.png" width="600"></p>
  
8. If the device is successfully programmed, **LED1 (LD2)** will be **blinking**, indicating that the dsPIC® DSC is enabled.
    <p align="left">
     <img  src="images/LED1.png" width="200"></p>

9. Run or stop the motor by pressing the push button **SW1.**. The LED **LED2(LD3)** is turned **ON** to show the button is pressed to start the motor.
     <p align="left">
     <img  src="images/LED2_SW1.png" width="450"></p>

10. Press the push button **SW2** to toggle the position command mode:

     - In Tracking Mode (<code>POSITION_COMMAND_MODE</code> = 0), the motor position follows the potentiometer **(POT1)** input.

     - In Repeat Mode (<code>POSITION_COMMAND_MODE</code> = 1), the motor alternates between the predefined positions <code>START_POSITION</code> and <code>END_POSITION</code> using the selected motion profile.

          <p align="left">
          <img  src="images/POT_SW2.png" width="350"></p> 

11. Press the push button **SW1** to stop the motor.



## 5.3  Data visualization through X2C-Scope Plug-in of MPLAB X

X2C-Scope is a third-party plug-in in MPLAB X, which helps in real-time diagnostics. The application firmware comes with the initialization needed to interface the controller with the host PC to enable data visualization through the X2C-Scope plug-in. Ensure the X2C-Scope plug-in is installed. For more information on how to set up a plug-in, refer to either the [Microchip Developer Help page](https://microchipdeveloper.com/mplabx:tools-plugins-available) or the [web page.](https://x2cscope.github.io/docs/MPLABX_Plugin.html)
 
1. To establish serial communication with the host PC, connect a micro-USB cable between the host PC and **connector J16** on the development board. This interface is also used for programming.


2. Ensure the application is configured and running as described under section [5.2 Basic Demonstration](#52-basic-demonstration) by following steps 1 through 10.

3. Open the **X2C-Scope** window by selecting **Tools>Embedded>X2CScope.**
      <p align="left">
       <img  src="images/x2cselection.png" width="400"></p>
 

4. **In the X2C-Scope Configuration** window, open the **Connection Setup** tab and click **Select Project.** This opens the drop-down menu **Select Project** with a list of opened projects. Select the specific project **pmsm** from the list of projects and click **OK.**
    <p align="left">
    <img  src="images/x2cprojectselection.png" width="350"></p>

5. To configure and establish the serial communication for **X2C-Scope**, open the **X2CScope Configuration** window, click on the **Connection Setup** tab and:
     - Set **Baudrate** as **115200**, which is configured in the application firmware. 
     - Click on the **Refresh** button to refresh and update the list of the available Serial COM ports connected to the Host PC. 
     - Select the specific **Serial port** detected when interfaced with the development board. The **Serial port** depends on the system settings

    <p align="left">
     <img  src="images/x2cconnectionsetup.png" width="350"></p>
 

6. Once the **Serial port** is detected, click on **Disconnected** and turn to **Connected**, to establish serial communication between the Host PC and the board.
     <p align="left">
    <img  src="images/x2cconnectionbutton.png" width="350"></p>


7. Open the **Project Setup** tab in the **X2CScope Configuration** window and,
     - Set **Scope Sampletime** as the interval at which <code>X2CScopeUpdate()</code> is called. In this application, it is every <code>62µs.</code> 
     - Then, click **Set Values** to save the configuration.

      <p align="left">
      <img  src="images/x2cprojectsetup.png" width="300"></p>


8.	Click on **Open Scope View** (in the **Data Views** tab of the **X2CScope Configuration** Window); this opens **Scope Window.**
     <p align="left">
      <img  src="images/x2cdataview.png" width="300"></p>
    	     
9. In the **Scope Window**, select the variables that must be watched. To do this, click on the **Source** against each channel, and a window **Select Variables** opens on the screen. From the available list, the required variable can be chosen. Ensure checkboxes **Enable** and **Visible** are checked for the variables to be plotted.
To view data plots continuously, uncheck **Single-shot.** When **Single-shot** is checked, it captures the data once and stops. The **Sample time factor** value multiplied by **Sample time** decides the time difference between any two consecutive data points on the plot.
    <p align="left">
    <img  src="images/x2cdatapointselection.png" width="550"></p>

10.	Click on **SAMPLE**, then the X2C-Scope window plots variables in real-time, which updates automatically.
     <p align="left">
     <img  src="images/x2csample.png" width="550"></p>
 

11.	Click on **ABORT** to stop.
     <p align="left">
     <img  src="images/x2cabort2.png" width="550"></p>


 ## Appendix:
 ## Tamagawa Protocol
 Tamagawa(T-Format) Protocol is a serial communication protocol from Tamagawa Seiki Co. based on the RS485 physical layer, for transferring digital data between encoders and controllers.  T-Format enables reliable transmission of absolute position values, diagnostic information, and supports both reading and writing of the encoder’s internal memory.



### Encoder Specifications:

The general encoder specifications are summarized in the table below:
  <p align="left">
     <img  src="images/enc_spec.png" width="550"></p>

### Communication Types

The T-Format protocol defines multiple communication transaction types:
    <p align="left">
     <img  src="images/TransactionType2.png" width="500"></p> 


### Frame Format

A typical communication frame in T-Format consists of structured fields, each transmitted as 10-bit packets (1 start bit + 8 data bits + 1 delimiter bit). 
  <p align="left">
     <img  src="images/FrameFormat.jpg" width="600"></p>
 The bit structure of each fields are defined below.

### Field Definitions

#### 1. Control Field:
Carries the Data ID information
     <p align="left">
          <img  src="images/CFbit.jpg" width="400"></p>
     <p align="left">
          <img  src="images/DataID_table.png" width="400"></p>   


#### 2. Status Field
Carries the diagnostic information
  <p align="left">
     <img  src="images/SFbit.jpg" width="400"></p>
Encoder error
  <p align="left">
     <img  src="images/enc_error_table.png" width="400"></p>    
Communication alarm 
  <p align="left">
     <img  src="images/comm_alarm_table.png" width="400"></p> 

#### 3. Data Field
  <p align="left">
     <img  src="images/DF.png" width="400"></p>

- ABS0 - ABS2: Absolute data in one revolution
- ABM0 - ABM2: Multi turn data
- ENID : Encoder ID
- ALMC : Encoder error and alarm data. ALMC bit structure:
  <p align="left">
     <img  src="images/ALMC.png" width="500"></p>
The structure of each data field is shown below:
  <p align="left">
     <img  src="images/DFbit.jpg" width="400"></p>


#### 4. CRC Field: 
Ensures data integrity using a cyclic redundancy check (CRC).
<p align="left">
     <img  src="images/CRCbit.jpg" width="400"></p>


### EEPROM Access
The protocol provides access to the encoder’s EEPROM for both read and write operations.
#### Writing to EEPROM
<p align="left">
     <img  src="images/EEPROMwriteF.jpg" width="250"></p>

- **ADF** (Address Field) : Address of EEPROM with LSB first
     <p align="left">
          <img  src="images/ADFbit.jpg" width="350"></p> 
- **EDF** (EEPROM Field) : 8-bit data with LSB first

#### Readout from EEPROM
<p align="left">
     <img  src="images/eeprom_read.jpg" width="250"></p>
Note: The completion of writing data to EEPROM is at 18ms max after receiving its request.



### Hardware Interface
The communication physical layer is implemented using RS485 differential signaling, as illustrated in the figure below.

<p align="left">
     <img  src="images/T_hardware_interface.png" width="700"></p>

### Implementation with dsPIC Device
Implementation of the T-Format protocol on dsPIC33A Digital Signal Controllers (DSCs) leverages the on-chip UART for serial communication, DMA for data handling, and CCP module for accurate timing control.
The timing diagram of the implementation is shown below.
<p align="left">
     <img  src="images/TimingDiagram_TFormat.png" width="800"></p>



 ## 6. REFERENCES:
For additional information, refer following documents or links.
1. Position Control of Permanent Magnet Synchronous Motors (DS70005608A)
2. MCLV-48V-300W Development Board User’s Guide [(DS50003297)](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/UserGuides/Motor-Control-Low-Voltage-48V-300W-Inverter-Board-Users-Guide-DS50003297.pdf)
3. dsPIC33AK512MC510 Motor Control Dual In-Line Module (DIM) Information Sheet [(DS70005553)](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/InformationSheet/dsPIC33AK512MC510-Motor-Control-Dual-In-Line-Module-DIM-Information-Sheet-DS70005553.pdf)
4. dsPIC33AK512MPS512 Family datasheet [(DS70005591)](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/DataSheets/dsPIC33AK512MPS512-Family-Data-Sheet-DS70005591.pdf)
5. MPLAB® X IDE User’s Guide [(DS50002027)](https://ww1.microchip.com/downloads/en/DeviceDoc/50002027E.pdf) or [MPLAB® X IDE help](https://microchipdeveloper.com/xwiki/bin/view/software-tools/x/)
6. [MPLAB® X IDE installation](http://microchipdeveloper.com/mplabx:installation)
7. [MPLAB® XC-DSC Compiler installation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/xc-dsc/install/)
8. [Installation and setup of X2Cscope plugin for MPLAB X](https://x2cscope.github.io/docs/MPLABX_Plugin.html)
9. [Microchip Packs Repository](https://packs.download.microchip.com/)
10. [Programming and Debugging the dsPIC33A on MPLAB X IDE v6.20 and IPE v6.20](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/)










