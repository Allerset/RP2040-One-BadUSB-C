# RP2040-One BadUSB Payloads (C)

A collection of BadUSB (HID Injection) payloads written in **C** for the **Waveshare RP2040-One** microcontroller. Developed and compiled in VS Code. This repository is actively maintained, and new payloads will be added regularly.

## 🛠️ Hardware & Development Environment
* **Board:** Waveshare RP2040-One (USB-A pluggable RP2040)
* **Language:** C (Pico C/C++ SDK)
* **IDE:** Visual Studio Code (VS Code)
* **Extensions & Libraries:** Raspberry Pi Pico VS Code Extension & TinyUSB HID Library

## 📂 Included Payloads
Currently, this repository includes **2 working payloads** (more coming soon):

1. **Quick Calculator (`01_Calculator`):**
   * Automatically opens the system Calculator upon plugging in the device.
2. **Video & Notepad Launcher (`02_Video_and_Notepad`):**
   * Launches a specific video (via browser/media player) and opens Notepad simultaneously.

## 🚀 Build & Flash Instructions
1. Clone or download this repository to your local machine.
2. Open the project folder in **VS Code**.
3. Ensure the **Raspberry Pi Pico** extension and required C SDK / TinyUSB libraries are installed.
4. Build/Compile the selected C project inside VS Code to generate the `.uf2` firmware file.
5. Hold the **BOOT** button on your RP2040-One while plugging it into your PC.
6. Drag and drop the compiled `.uf2` file into the `RPI-RP2` drive. The device will reboot and execute the payload automatically.

## 🗺️ Roadmap
* [x] Payload 1: Open Calculator
* [x] Payload 2: Open Video & Notepad
* [ ] More custom C payloads coming soon...

## ⚠️ Disclaimer
**For educational and authorized security testing purposes only.** 
The author is not responsible for any misuse, damage, or legal consequences caused by this project. Always obtain explicit permission before running these payloads on any system you do not own.
