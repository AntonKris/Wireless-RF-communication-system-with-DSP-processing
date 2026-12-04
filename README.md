
## Wireless RF Communication System with DSP Audio Generation

## 1. Project Overview
The goal of this project was to establish wireless RF communication between two **Arduino Pro Micro (8 MHz)** development boards using **nRF24L01** transceivers. On the transmitter side, pressing a push button sends a trigger signal to the receiver. Upon receiving the signal, the receiver triggers the **TMS320C6713 DSK** DSP development board to generate a corresponding audio output. The transmitter unit also features an additional push button that allows the user to select between different audio tones.


## 2. My Contributions
My primary responsibility was designing a **single, unified printed circuit board (PCB)** capable of functioning as either the transmitter or the receiver unit, fulfilling all hardware, mechanical, and power requirements across both roles:

* **Unified Transmitter / Receiver Operation:**
  * Designed a single versatile PCB layout that integrates the **Arduino Pro Micro** development board and the **nRF24L01** transceiver, allowing the exact same board design to be used on both the transmitting and receiving ends.
* **Transmitter Mode Requirements:**
  * Optimized component placement and routing to provide sufficient board space and accessible pads for soldering additional peripherals (push buttons for triggering and tone selection).
* **Receiver Mode & DSP Integration:**
  * Engineered a secure and reliable mechanical/electrical interface to mate directly with the corresponding female pin header(J1) on the **TMS320C6713 DSK** DSP development board.
* **Flexible Power Distribution:**
  * Included a dedicated connector for an external power supply (supporting standalone transmitter or receiver operation).
  * Implemented power routing on the same PCB to allow the unit, when configured as a receiver, to draw power directly from a dedicated pin header(J3) on the DSP development board.

    
## 3. Schematic

This section contains the electrical schematics of the transmitter and receiver units, illustrating their main components, connections, and power supply interfaces.

<img width="1178" height="644" alt="image" src="https://github.com/user-attachments/assets/0beb6a5c-45a5-460f-a5d1-32ee9a6796f2" />


## 4. PCB Design
PCB was designed **EasyEDA**. The following images show the top and bottom layers.

| Top Layer | Bottom Layer |
|:---:|:---:|
| <img width="858" height="291" alt="image" src="https://github.com/user-attachments/assets/6e2de79e-cbee-4083-b2e0-70a55fa3a645" />| <img width="841" height="272" alt="image" src="https://github.com/user-attachments/assets/37a903ff-e5cd-4e51-a3c9-0e9b0b704e7b" />
 |



## 5. PCB Assembly Instructions


| Top Layer | Bottom Layer |
|:---:|:---:|
| <img width="1200" height="1600" alt="WhatsApp Image 2026-05-30 at 17 59 49" src="https://github.com/user-attachments/assets/ccd4130b-9b62-42a8-a04e-3024516a0031" />|  <img width="1200" height="1600" alt="WhatsApp Image 2026-05- 17 59 49" src="https://github.com/user-attachments/assets/38ab89c6-e4d2-4004-b561-57dedb4d95df" />
 |



### Transmitter PCB – Battery
To power the transmitter unit, connect an external 2S lithium battery to the RAW and GND pads.

### Receiver PCB – Jumper Configuration

The receiver PCB requires additional soldering configurations depending on the intended power supply arrangement.

- **J1:** Solder 0 Ω resistors at the designated J1 positions on the receiver PCB to establish the required connections.
- **J3:** Solder 0 Ω resistors at the designated J3 positions on the separate power supply PCB. This configuration enables the power supply to be routed to the receiver unit through the DSP development board.

These 0 Ω resistors act as solder jumpers, allowing specific connections to be established depending on the PCB configuration.

## 6. Assembled Hardware

The following images show the completed hardware assemblies, including the transmitter and receiver units.

### Transmitter Unit
<img width="1080" height="1920" alt="WhatsApp Image 2026-05-31 at 18 09 42" src="https://github.com/user-attachments/assets/27f984b9-bc83-4efc-b8db-6b743051e919" />


### Receiver Unit

<img width="1200" height="1600" alt="WhatsApp Image 2026-05-31 at 18 22 20" src="https://github.com/user-attachments/assets/df769176-6af9-41c8-a69a-18d9cb877f41" />


## 7. Project Demonstration

A video demonstration of the completed system is available below:


https://github.com/user-attachments/assets/07afb799-8707-40d8-b20c-79905bd769c0



