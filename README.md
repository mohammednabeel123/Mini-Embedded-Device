# 🎮 Mini Embedded Device (ESP32 Handheld Console)

A custom embedded system built using the ESP32, featuring a graphical display, button-based input, and a multi-screen user interface.

This project focuses on **low-level embedded programming**, **hardware interaction**, and **real-time system design**.

---

## 🧠 Project Overview

The Mini Embedded Device is a handheld system designed to simulate a small interactive console.

It integrates:

* A TFT display for graphical output
* Physical buttons for user input
* A structured UI system with multiple screens

The system is built using **ESP-IDF and C/C++**, following embedded development best practices.

---

## 🎯 Objectives

* Build a complete embedded system from scratch
* Understand hardware-software integration
* Implement real-time input handling
* Design a structured UI system for constrained devices

---

## ⚙️ Hardware Components

* ESP32 Development Board
* ILI9341 TFT Display (SPI)
* Push Buttons (GPIO input)
* Breadboard + jumper wires

---

## 🛠️ Tech Stack

* **Language:** C / C++
* **Framework:** ESP-IDF
* **RTOS:** FreeRTOS (ESP32 built-in)
* **Communication:** SPI (display)
* **Input Handling:** GPIO

---

## 🔧 System Architecture

The system is structured into layers:

```text
main.c          → system entry point
tft.c / tft.h   → display driver (low-level)
ui.c / ui.h     → UI rendering and navigation
input.c         → button handling (GPIO)
```

---

## 🚀 Core Features

* 📺 TFT display rendering using ILI9341
* 🎮 Button-based navigation system
* 🧭 Multi-screen interface (home, menus, apps)
* ⚡ Real-time input handling
* 🧱 Modular code structure (driver + UI separation)

---

## 🖥️ How It Works

1. System initializes ESP32 peripherals
2. Display driver sets up SPI communication
3. UI system renders the home screen
4. Buttons are read via GPIO
5. User input updates the UI state in real-time

---

## ▶️ Getting Started

### 1. Install ESP-IDF

Follow official guide:
[https://docs.espressif.com/projects/esp-idf/en/latest/esp32/](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)

---

### 2. Build the project

```bash
idf.py build
```

---

### 3. Flash to ESP32

```bash
idf.py -p COMx flash monitor
```

Replace `COMx` with your port.

---

## 🔮 Future Improvements

* Game implementation (Snake / Tetris)
* Persistent settings storage
* Better UI animations
* Sound output integration
* Custom PCB design

---

## 🧠 What I Learned

* Embedded system architecture design
* Working with hardware peripherals (SPI, GPIO)
* Real-time task handling with FreeRTOS
* Debugging hardware + software integration
* Writing modular and scalable embedded code

---

## 📌 Status

🚧 In active development

---
