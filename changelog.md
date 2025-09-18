# mclv48v300w-33ak512mc510-pmsm-position-control-abs-enc-tamagawa v1.0.0
### Release Highlights
This is the first version of firmware for Position Control FOC of a PMSM with Tamagawa Absolute Encoder on MCLV-48V-300W board[(EV18H47A)](https://www.microchip.com/en-us/development-tool/ev18h47a) with dsPIC33AK512MC510 MC DIM[(EV67N21A)](https://www.microchip.com/en-us/development-tool/ev67n21a). 

The code is set up for running the following motor:
- Leadshine Servo Motor [(ELVM6020V24EH-M17-HD)](https://www.leadshine.com/product-detail/ELVM6020V24EH-M17-HD.html)

The firmware is tuned for no load conditions. To achieve optimal performance under loaded conditions, the control parameters in the firmware may need additional tuning.

### Features Added\Updated
- Motion Profile Generation: Supports S-Curve (3rd order) and Trapezoidal (2nd order) motion profiles
- Dynamic braking 
- DC bus voltage compensation
- Over Voltage Fault
- Over Current Fault
	1. Software limit on the phase current
	2. DC Bus current protection using dsPIC features such as PWM PCI, comparator and DAC
