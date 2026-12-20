# IR-Break-Beam-Object-Detection-System
An Arduino-based object counting system using IR break-beam sensing, real-time LED indicators, buzzer alerts, debouncing and reset functionality, with preliminary validation using Tinkercad Circuits.
# Arduino IR Break-Beam Object Counter

An embedded system designed to detect and count objects passing through an infrared beam, with real-time visual and audible feedback.

Developed as part of the **Microsoft Innovations Club (MIC) – IoT Department Stage 2 Recruitment Challenge, VIT Chennai**.

## Project Overview

The system uses an Arduino Uno R3 and an IR break-beam sensor pair to detect objects passing between an infrared transmitter and receiver. Whenever an object interrupts the beam, the Arduino registers a count and provides visual and audible feedback.

A preliminary simulation was developed using Tinkercad Circuits to validate the counting logic and circuit connections before physical hardware implementation.

## Problem Statement

Manual object counting can be inefficient, time-consuming and prone to human error. An automated object counting system provides a simple and cost-effective solution for applications such as inventory management, conveyor belts and entry monitoring.

## Objectives

- Automatically detect and count passing objects.
- Prevent multiple counts for a single object.
- Provide real-time visual and audible feedback.
- Implement manual counter reset functionality.
- Develop a reliable, low-cost embedded system.

## Components Required

| Component | Quantity |
|---|---:|
| Arduino Uno R3 | 1 |
| IR Break-Beam Sensor Pair (SEN0503) | 1 |
| Breadboard | 1 |
| Green LED | 1 |
| Red LED | 1 |
| 220 Ω / 330 Ω Resistors | 2 |
| Buzzer | 1 |
| Push Button | 1 |
| Jumper Wires | As required |
| USB Data Cable | 1 |

An additional push button is used in the simulation to represent IR beam interruption.

## Technologies and Tools Used

- Arduino Uno R3
- Arduino IDE
- Embedded C/C++
- Tinkercad Circuits
- Infrared Sensing
- Digital Electronics
- Serial Communication
- GitHub

## Circuit Connections

| Component | Arduino Pin |
|---|---|
| IR Receiver Output | D2 |
| Reset Push Button | D3 |
| Green LED | D8 |
| Red LED | D9 |
| Buzzer | D10 |
| Sensor Power Supply | 5V |
| Common Ground | GND |

Both LEDs are connected in series with individual current-limiting resistors.

## Working Principle

1. The IR transmitter continuously emits infrared light towards the receiver.
2. When the beam is uninterrupted, the green LED indicates that the system is ready.
3. When an object interrupts the beam, the receiver output changes.
4. The Arduino detects the change and increments the object count.
5. The red LED turns on and the buzzer provides audible feedback.
6. When the object is removed, the green LED turns on again.
7. The push button resets the object count to zero.
8. The running count is displayed through the Serial Monitor.

## System Architecture

IR Transmitter → IR Beam → IR Receiver → Arduino Uno → Object Detection and Counting → LED Indicators, Buzzer and Serial Monitor

## Key Features

- Automatic object detection and counting
- Edge-based detection to prevent duplicate counts
- Software debouncing
- Real-time LED status indication
- Audible detection alerts
- Manual counter reset
- Non-blocking timing using millis()
- Real-time serial monitoring

## Tinkercad Simulation

The preliminary circuit was simulated using Tinkercad Circuits.

Since the exact IR break-beam sensor was not used in the simulation, a push button was configured to imitate beam interruption.

Pressing the button represents an object blocking the beam, while releasing it represents the object moving away.

The simulation enables testing of the counting algorithm, LED indicators, buzzer and reset functionality independently of the physical IR sensor.

### Simulation Link

https://www.tinkercad.com/things/fkkvYdEixUt-ir-break-beam-sensor/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=el9sQbUVr6cOqBOdFky-FnoMTsNx6TiSEiV43ETrHzg

### Simulation Screenshot

<img width="427" height="334" alt="image" src="https://github.com/user-attachments/assets/73269ec6-6841-4639-ad9c-9506ded46aac" />

<img width="1280" height="454" alt="IR Break-Beam Sensor" src="https://github.com/user-attachments/assets/f477d25c-ad65-42a5-b080-e2d679a4a343" />


## Programming Logic

The Arduino continuously monitors the digital input connected to the sensor.

Edge detection ensures that the count increases only when the beam transitions from an uninterrupted state to an interrupted state.

A debounce interval of 30 milliseconds is used as an initial setting to filter unwanted signal fluctuations.

The millis() function enables non-blocking timing, allowing the Arduino to continue monitoring inputs while controlling the buzzer.

The buzzer alert duration is set to 150 milliseconds.

## Challenges Faced and Troubleshooting

### Excessive GPIO Current

During the preliminary simulation, Tinkercad reported a current of 45.7 mA through Arduino digital pin D8, exceeding the absolute maximum limit of 40 mA.

The issue was traced to the placement of the current-limiting resistor within the same electrically connected breadboard column, effectively bypassing the resistor.

The proposed correction was to reposition the resistor across separate breadboard columns, ensuring that it is connected in series with the LED.

### Preventing Duplicate Counts

Continuous detection of an interrupted beam could result in multiple counts for a single object.

Edge detection and software debouncing were implemented to address this issue.

### Sensor Availability

A push button was used as a temporary substitute for the IR break-beam sensor during preliminary simulation and software development.

## Results

The preliminary simulation successfully demonstrated object-count increments and beam-state transitions through the Serial Monitor.

Further testing is required to confirm the corrected LED wiring, complete output functionality and physical IR sensor performance.

| Test | Status |
|---|---|
| Object counting logic | Demonstrated |
| Beam-state transitions | Demonstrated |
| LED circuit correction | Verification pending |
| Buzzer functionality | Verification pending |
| Reset functionality | Verification pending |
| Physical sensor testing | Pending |

## Real-World Applications

- Industrial conveyor belt counting
- Inventory management
- Automated entry monitoring
- Production line automation
- Packaging systems
- Visitor counting systems

## Future Improvements

- LCD or OLED display for standalone operation
- Bidirectional object counting using two sensors
- Wireless monitoring using ESP32 and MQTT
- EEPROM-based count storage
- Configurable target-count alerts
- Object counting speed measurement
- Custom PCB design

## Learning Outcomes

Through this project, I explored:

- Arduino programming and microcontroller interfacing
- Digital input and output operations
- Infrared sensing principles
- Breadboard connectivity and circuit debugging
- Current-limiting resistor calculations
- Edge detection and software debouncing
- Non-blocking programming
- Hardware simulation and troubleshooting

## Demo Video
<img width="1600" height="723" alt="WhatsApp Image 2026-12-16 at 8 26 09 PM" src="https://github.com/user-attachments/assets/5952bc23-ac47-449e-bd18-9399edb60f92" />

https://github.com/varshini-arunkumar/IR-Break-Beam-Object-Detection-System/blob/main/WhatsApp%20Video%202026-12-16%20at%208.33.33%20PM%20(1).mp4

## Author

**Varshini Arunkumar**

B.Tech – Electronics and Communication Engineering  
VIT Chennai

Interests: Embedded Systems | IoT | Electronics | Hardware Development

GitHub: https://github.com/varshini-arunkumar

---

Developed as a hands-on exploration of embedded systems, sensor interfacing and automation.
