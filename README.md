# Firmware Practice on Raspberry Pi 5

This repository contains C programs for practicing **firmware-style development** on a Raspberry Pi 5. The focus is on **direct GPIO manipulation** using the `libgpiod` library, with code compiled and run via SSH from a host computer (Mac).

---

## Table of Contents
- [Project Setup](#project-setup)
- [Wiring Diagram](#wiring-diagram)
- [Programs](#programs)
  - [blink_gpiod.c](#blink_gpiodc)
  - [new_program.c](#new_programc)
- [Compilation & Running](#compilation--running)
- [Notes & Tips](#notes--tips)

---

## Project Setup

1. Raspberry Pi 5 with **Raspberry Pi OS** installed.  
2. Enable SSH via the desktop GUI or `sudo raspi-config`.  
3. Access Pi from Mac using:

   ```bash
   ssh pi@<Pi_IP_address>
Install GPIO library:

bash
Copy code
sudo apt update
sudo apt install gpiod libgpiod-dev
Optional: Add your user to the gpio group to avoid using sudo:

bash
Copy code
sudo usermod -aG gpio <username>
Wiring Diagram
LED 1:

Anode (long leg) → GPIO17 (physical pin 11)

Cathode (short leg) → 220Ω resistor → GND (physical pin 6)

LED 2: (for multi-LED programs)

Anode → GPIO27 (physical pin 13)

Cathode → 220Ω resistor → GND

Always power off the Pi when connecting/disconnecting GPIO circuits.

Programs
blink_gpiod.c
Blinks a single LED on GPIO17.

Implements signal handling to safely turn off LED on Ctrl+C.

Demonstrates basic GPIO output using libgpiod.

new_program.c
Blinks two LEDs alternately on GPIO17 and GPIO27.

Signal handling included for safe cleanup.

Example of handling multiple GPIO outputs simultaneously.

Compilation & Running
Compile a program:

bash
Copy code
gcc -o <executable_name> <source_file.c> -lgpiod
Run a program:

bash
Copy code
sudo ./<executable_name>
If your user is in the gpio group, sudo is not required.

Stop a running program: Press Ctrl+C to run the cleanup handler.

Notes & Tips
Workflow: Edit → Compile → Run → Test → Commit → Push.

Version control: Commit every change to GitHub to track progress:

bash
Copy code
git add <file>
git commit -m "Describe changes"
git push
Keep wiring diagrams and notes updated for each new program.

This setup mirrors professional firmware development: code written on a host machine, compiled and executed on embedded hardware.
