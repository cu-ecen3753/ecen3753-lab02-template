# ECEN 3753 Lab 2: Interrupts, Timers and the Gyroscope

ECEN 3753: Real-Time Operating Systems, University of Colorado Boulder, Spring 2027.

This is the Lab 2 starter template. Do not work in this repository: make your own private copy.

## Start the lab

1. Click **Use this template**, then **Create a new repository**.
2. Owner: your own account. Name: `ecen3753-lab02-YOUR-USERNAME`. Visibility: **Private**. Click **Create repository from template**.
3. In your new repository: **Settings**, **Collaborators**, **Add people**, and add each course staff GitHub username listed on Canvas.
4. Clone your repository (ECEN 3753 Setup Guide, section 8.6).

## What is here

`Gyro_Driver/Gyro_Driver.c` and `Gyro_Driver/Gyro_Driver.h`: a small SPI driver for the board's L3GD20 gyroscope.
Copy them into `Core/Src` and `Core/Inc` of your STM32CubeIDE project as the Lab 2 instructions describe (Task 6.1).
Do not change them: write your own gyroscope code in `Application_Code.c` and `Application_Code.h`, using the driver's functions.
The register values the driver writes are explained in the L3GD20 datasheet; decoding them is part of the lab.

## What you commit

Follow section 9 of the Lab 2 instructions: the whole STM32CubeIDE project (without the `Debug` folder, which `.gitignore`
excludes), `TESTING.md` and `WRITEUP.md`. Then submit the URL of **your** repository on the Lab 2 assignment in Canvas.
The graded version is the last commit you pushed before your Canvas submission time.

Your lab work is individual work under the CU Boulder Honor Code: keep your repository private.
