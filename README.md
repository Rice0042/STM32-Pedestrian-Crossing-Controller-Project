# STM32-Pedestrian-Crossing-Controller-Project
Pedestrian crossing controller using STM32F407 and RTX5
Project Overview
This project is a pedestrian-crossing traffic light controller using the STM32F407 Discovery board and Keil RTX5 RTOS.

The system allows pedestrians to request a crossing by pressing a button.

The controller manages traffic lights using timers, threads, interrupts, and a mutex.

Hardware
STM32F407 Discovery Board
Green LED (PD12)
Orange LED (PD13)
Red LED (PD14)
Blue LED (PD15)
User Button (PA0)
Software
Keil MDK / uVision
CMSIS-RTOS2
RTX5
STM32 HAL
C Programming Language
How It Works
Green light starts ON.
Pedestrian presses the blue button.
Controller records the request.
Yellow light turns ON.
Red and pedestrian WALK lights turn ON.
Red stays ON during the clearing period.
Green light turns ON again.
RTOS Features
Feature	Location	Purpose
Multithreading	controller.c	Runs logic and output tasks
Mutex	controller.c	Protects shared data
Software Timer	controller.c	Controls timing
Thread Flags	controller.c	Sends task notifications
Interrupt	button_irq.c	Detects button presses
Project Files
main.c: Starts the RTOS
board.c: Hardware initialization
board.h: Board definitions
controller.c: Traffic control logic
controller.h: Controller definitions
button_irq.c: Button interrupt
Build Instructions
Open the project in Keil uVision.
Select the STM32F407 target.
Ensure STM32 HAL and RTX5 are configured.
Build the project.
Connect the Discovery board.
Download the program.
Press the blue button to test.
Project Status
Development and hardware testing in progress.

Author
Samuel Yang SENG3400 Final Project
