# Aellay

I have constructed a personal assistant incorporating a 2.8’’ display, microphone, sound system (with volume control), audio socket and SD card – as well as two infra-red transmitters at the corners. It sits on my desk and ‘wakes up’ to respond to my queries (voice output), record voice notes, provide flash cards and mathematical equations to help with learning and also act as an infra-red control for my living area. Headphones can also be connected to use for private late night work.


---


## What It Can Do

Desk mate:
A pair of animated ‘eyes’ which move and recognise your feelings and also display some text/notes whilst I work.

Voice and audio:
Press a button to send a query and receive an audio response – or make audio recordings to store on a microSD card to capture any thoughts which may come to me.

Learning aid:
Turn over cards, take tests and view equations/conversions. Also set timers – all without having to open further browser windows.

IR remote control:
3-pin IR emitter positioned at opposite corners provide extended coverage to avoid needing to search for other remote controls.

Silent operation:
Turn the audio volume right down and connect headphones to the 3.5mm socket for working at night.

Battery level:
Monitors battery voltage using a voltage divider to advise me when it is necessary to re-connect.

Optional telescope interface:
Unused header pins may be used to connect to my STM32F411 movement controller (using just 3.3V TX, RX and shared GND lines) to relay OnStep commands – avoiding the need to add Wi-Fi functionality to this controller.


---

## Speciality
Hidden controls:
Five buttons use a resistor network to share one ADC input – keeping the front panel uncluttered and avoiding use of half the ESP32-S3’s GPIOs.

Hardware audio:
Both a dedicated microphone and audio-DAC are used plus a physical control on the PAM8403. Decoupling capacitors are also placed close to the 5V supply to prevent audio outputs from producing a ‘hums’ sound.

My workbench design:
Rather than being a generic development platform, this shares components and working practice with my other projects – including both an EasyEDA board and Fusion 360 case as well as STM32 and OnStep work.

---


## Components

MCU – ESP32-S3 DevKitC-1 (N8) 
2.8” SPI Touched TFT (320×240) with on-board microSD Microphone 
INMP441 (I2S) DAC  
PCM5102A (3.5mm) – SCK connected to GND (on board) Audio amp & speaker 
PAM8403 with volume control and 
3W 8Ω speaker (PWR- to GND) 
3 pin infra-red transmitters connected in parallel to GPIO38 
5 push-button resistive matrix on GPIO2 (ADC1)
internal pull-ups disabled 
Battery – 3.7V, TP4056 charge circuit, 5V boost supply and 470uF & 100nF capacitors. 
A 100k/100k voltage divider is also connected to GPIO1. 
Additional – U7 and U8 for additional sensors and/or 3.3V UART interface.


---

## Software & Firmware Part



ESP32 – both cores:
I2S and display (TFT/eye) functions will be maintained to ensure smooth operation of buttons and voice responses.

SD card:
Read and write notes, flash cards and audio files. Transmit NEC and raw infrared signals from GPIO38.

ADC:
Sample GPIO1 and GPIO2 using filters (averaging and deadbands) – avoiding digital inputs.

Bridge (optional):
Execute a separate, non-blocking TCP to UART ‘bridge’ function on a dedicated socket, when connected to an STM32F411.

---


## Images


The schematic:

<img width="3500" height="2306" alt="Schematic_Allay_2026-12-21" src="https://github.com/user-attachments/assets/4720bcf0-c456-4a50-a1a8-2026b575f232" />

The PCB desigm:

(copper ground invisible)
<img width="546" height="690" alt="image" src="https://github.com/user-attachments/assets/873250ff-b453-4792-aa3f-06ca73bea811" />

This PCB is not for fabrication. it was built to see shared pinouts. as each component of this device goes to different places, tthere will be no meaning to send this to fabrication.
But im givint the 2D and 3D view of the PCB.

<img width="533" height="903" alt="Screenshot 2026-12-18 000826" src="https://github.com/user-attachments/assets/8f588ccf-0c3b-4f10-b3d7-69332d079a59" />
<img width="519" height="890" alt="Screenshot 2026-12-18 000913" src="https://github.com/user-attachments/assets/e7cb652c-34b5-41fd-a703-cd76f0f6b57c" />
<img width="693" height="779" alt="Screenshot 2026-12-18 001027" src="https://github.com/user-attachments/assets/24e3d9b6-7d27-4eaa-804e-572b3c028856" />


---

## Bills of Materials(BOM)
| Item | Qty | Supplier | Cost/item | Total Cost | Link |
| :--- | :---: | :--- | :---: | :---: | :--- |
| ESP32-S3 Core Board | 1 | RoboticsBD | $7.57 | $7.57 | https://store.roboticsbd.com/development-boards/2367-esp32-s3-wroom-1-dual-type-c-usb-n16r8-micropython-board-robotics-bangladesh.html |
| INMP441 I2S Microphone Module | 1 | RoboticsBD | $1.96 | $1.96 | https://store.roboticsbd.com/sensors/1753-inmp441-compatible-omnidirectional-microphone-module-robotics-bangladesh.html |
| PCM5102A I2S DAC Module | 1 | RoboticsBD | $3.57 | $3.57 | https://store.roboticsbd.com/audio-voice-piezo-buzzer-speech-module/4097-pcm5102a-i2s-dac-sound-card-board-with-phat-35mm-stereo-output-black-robotics-bangladesh.html |
| 3W 8Ω Enclosed Speaker | 1 | RoboticsBD | $3.12 | $3.12 | https://store.roboticsbd.com/sound-sensor-robotics-bangladesh/2307-stereo-enclosed-speaker-3w-8-robotics-bangladesh.html |
| 3.7V Li-Po Battery + TP4056 | 1 | Hossain electronics | $3.00 | $3.00 | |
| Passive components | 1 | RoboticsBD | $1.50 | $1.50 | https://store.roboticsbd.com/electronic-switches/2520--momentary-tactile-push-button-switch-12-x-12mm-x-12mm-robotics-bangladesh.html |
| 2.8" SPI Touch TFT Display | 1 | RoboticsBD | $9.54 | $9.54 | https://store.roboticsbd.com/display/2465-tft-lcd-28-240320-rgb-spi-display-with-touchscreen-robotics-bangladesh.html |
| PAM8403 Audio Amplifier Module | 1 | RoboticsBD | $0.60 | $0.60 | https://store.roboticsbd.com/electronics-module/1324-pam8403-audio-amplifier-module-robotics-bangladesh.html |
| 3-Pin IR Transmitter Modules | 1 | RoboticsBD | $0.80 | $0.80 | https://store.roboticsbd.com/sensors/1727-ir-infrared-transmitter-module-robotics-bangladesh.html |
| Estimated total shipping | 1 | | | $2.00 | |

---





