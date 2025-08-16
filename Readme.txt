Robot Overview
The robot has two modes - 
Manual mode: Controlled by the ESP32 via Blynk app
Autonomous mode: Follows a line using sensors and logic implemented on the MSP430

Hardware and Pin Mapping for MSP430
Used for motor control and line following.

** Motors (on P2) **
MOTOR_A_DIR: P2.5 → Direction pin for motor A
MOTOR_B_DIR: P2.1 → Direction pin for motor B
MOTOR_A_PWM: P2.4 → PWM signal to control speed of motor A (TA1.1)
MOTOR_B_PWM: P2.2 → PWM signal to control speed of motor B (TA1.2)

** Line Sensors (on P1, analog) **
Left sensor: ADC input channel 7 → Corresponds to P1.7
Right sensor: ADC input channel 4 → Corresponds to P1.4

** Command Inputs from ESP32 (Digital inputs on P1 and P2) **
Used to receive button press commands from ESP32 (manual mode).
P1.1: UP
P1.2: DOWN
P1.3: LEFT
P1.5: RIGHT
P2.3: DONUT RIGHT (commented out)
P2.6: DONUT LEFT (commented out)
P2.0: MODE switch (manual/autonomous toggle)

** LED Indicators (on P1) **
P1.0 and P1.6: Used to indicate sensor states or blink when buttons are pressed

** ESP32 **
Used for WiFi + Blynk app integration and to send control signals to MSP430.

** GPIO Pins used **
GPIO 18: DOWN
GPIO 2: RIGHT
GPIO 4: LEFT
GPIO 19: UP
GPIO 23: MODE select pin
GPIO 34: DONUT LEFT
GPIO 35: DONUT RIGHT

** Display **
OLED: I2C connected to GPIO 21 (SDA) and GPIO 22 (SCL)
Shows current robot state (directional input, mode, and donut action, distance value) on the LED screen

There is no UART, SPI, or I2C communication between the ESP32 and MSP430—only GPIO-based interfacing for mode selection and direction commands.

** Blynk App Functionality **
Blynk sends control commands to ESP32 via virtual pins:
V0–V3: Directional buttons (UP, DOWN, LEFT, RIGHT)
V4: Mode (Manual / Autonomous)
V5, V6: Donut actions