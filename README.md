# Edge AI-Powered Autonomous Defect Detection and Motor Control System

![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![PyTorch](https://img.shields.io/badge/PyTorch-%23EE4C2C.svg?style=for-the-badge&logo=PyTorch&logoColor=white)
![C](https://img.shields.io/badge/c-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white)
![STM32](https://img.shields.io/badge/STM32-03234B?style=for-the-badge&logo=stmicroelectronics&logoColor=white)
![TensorRT](https://img.shields.io/badge/TensorRT-76B900?style=for-the-badge&logo=nvidia&logoColor=white)

An autonomous surface inspection and motor control system designed for industrial production lines, operating on the principle of zero defects by eliminating the human factor. The project synchronizes Edge AI-based image processing with embedded system (STM32) motor control via asynchronous serial communication (UART).


## 🌟 Project Purpose and Overview

This project is an autonomous system capable of detecting defects on the surface of products flowing on a conveyor belt (such as fabrics, sheet metals, etc.) in real-time, within milliseconds.
Images captured via a webcam are processed using the **YOLOv8** architecture optimized with **NVIDIA TensorRT**. When a defect is detected, the Python application sends a hardware interrupt signal to the STM32 microcontroller via **UART**. The STM32, implementing a Finite State Machine (FSM) architecture, transitions to a fault state, brings the motor to a safe "Soft-Stop" (gradual deceleration) to prevent hardware damage, displays a warning on the I2C LCD screen, and pauses production until operator confirmation is received.

## 🛠️ Technologies and Hardware Used

### Hardware
*   **STM32 Nucleo-F401RE:** Main microcontroller (brain).
*   **L293D Motor Driver & DC Motor:** Production line conveyor simulation.
*   **16x2 I2C LCD Display:** Real-time system status indicator.
*   **Peripherals:** Push button (operator approval - EXTI), LEDs, Buzzer.
*   **Webcam:** Image acquisition sensor.

### Software
*   **Artificial Intelligence:** Ultralytics YOLOv8, PyTorch, OpenCV, NVIDIA TensorRT.
*   **Embedded Software:** STM32CubeIDE, C programming language, HAL Libraries.
*   **Communication:** PySerial (UART - 115200 Baud Rate).

## ⚙️ System Architecture (FSM - Finite State Machine)

The embedded software is structured using a Finite State Machine (FSM) to ensure system reliability:
1.  **STATE_RUNNING:** The motor rotates at 80% PWM duty cycle, Green LED is active, and the LCD displays "Defect-Free Prod".
2.  **STATE_FAULT:** When the UART RX interrupt triggers, the motor decelerates via **Soft-Stop** and halts. Red LED turns on, Buzzer sounds, and the LCD displays "! DEFECT DETECTED !".
3.  **STATE_RECOVERY:** Once the operator removes the defective product from the line and presses the physical button (EXTI), the system silences the alarm and reverts to `STATE_RUNNING`.

---

## 🚀 Setup and Run

### 1. STM32 (Embedded) Installation
1. Clone this repository:
   ```bash
   git clone https://github.com/yourusername/Edge-AI-Autonomous-Defect-Detection.git
   ```
2. Open STM32CubeIDE and select `File -> Open Projects from File System`, then select the root directory of this project.
3. Click the hammer icon (Build) to compile the code.
4. Connect your STM32 Nucleo board via USB and click the green Run button to flash the code onto the board.

### 2. AI & Vision (Python) Installation
1. Navigate to the `AI_Vision_System` directory and create a new virtual environment:
   ```bash
   cd AI_Vision_System
   python -m venv venv
   # On Windows:
   .\venv\Scripts\activate
   # On Linux/macOS:
   source venv/bin/activate
   ```
2. Install the required dependencies:
   ```bash
   pip install -r requirements.txt
   ```
3. *(Optional)* If you wish to train the model with your own dataset, run `train.py` and then execute `export.py` to compile the model weights to TensorRT format.
4. Run the inference script to start webcam acquisition and motor integration:
   ```bash
   python main_inference.py
   ```

## 🤝 Contributing
This project is open-source and open to pull requests (PRs) aimed at educational and industrial improvements. Feel free to use the "Issues" tab to report bugs or request features.

## 📝 License
This project is licensed under the MIT License. See the `LICENSE` file for details.
