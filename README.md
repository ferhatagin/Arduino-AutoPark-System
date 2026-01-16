# Arduino AutoPark System

A smart parking system built with Arduino that manages parking slot availability, detects vehicle speed, and controls an entrance gate automatically.

## 📝 Project Description

This project demonstrates a comprehensive automated parking lot system. It utilizes ultrasonic sensors to track the number of cars inside the parking area and an IR sensor array to calculate the speed of entering vehicles. The system displays real-time information on an LCD screen, including current occupancy and the speed of the last vehicle. A servo motor acts as an automated gate barrier that opens when a vehicle is detected (if there is space available) and closes automatically.

## ✨ Features

-   **Automatic Gate Control**: A servo motor mimics a barrier gate, opening for entering and exiting vehicles.
-   **Occupancy Tracking**: Counts vehicles entering and exiting to maintain a real-time count of occupied spots (Max 5 spots by default).
-   **Full Lot Prevention**: The gate will not open for entry if the parking lot is full (5/5).
-   **Speed Detection**: Calculates and displays the speed of vehicles passing through the entrance using dual IR sensors.
-   **Real-Time Display**: A 20x4 I2C LCD screen shows the current occupancy status (e.g., "Doluluk: 3/5") and the calculated speed (e.g., "Hiz: 12.5 km/h").

## 🛠 Hardware Requirements

To build this project, you will need the following components:

-   **Microcontroller**: Arduino Uno or Nano
-   **Display**: 20x4 LCD Display with I2C module
-   **Sensors**:
    -   2x Ultrasonic Sensors (HC-SR04) - *One for Entry, One for Exit*
    -   2x IR (Infrared) Obstacle Sensors - *For speed measurement*
-   **Actuator**: 1x Servo Motor (SG90 or MG995)
-   **Power Supply**: 5V Power source (USB or Battery)
-   **Miscellaneous**: Breadboard, Jumper Wires

## 🔌 Pin Configuration

Connect the components to the Arduino as defined in the code:

| Component | Pin Type | Arduino Pin | Description |
| :--- | :--- | :--- | :--- |
| **Entry Sensor** | Trig | D2 | Detection for entry gate |
| | Echo | D3 | |
| **Exit Sensor** | Trig | D4 | Detection for exit gate |
| | Echo | D5 | |
| **Speed Sensor 1** | Out | D6 | First point for speed trap |
| **Speed Sensor 2** | Out | D7 | Second point for speed trap |
| **Servo Motor** | Signal | D9 | Controls the gate arm |
| **LCD Display** | SDA | A4 | I2C Data |
| | SCL | A5 | I2C Clock |

*Note: The LCD I2C address is set to `0x27`. If your screen doesn't work, try `0x3F`.*

## ⚙️ Software Dependencies

This project requires the following Arduino libraries:
1.  **Wire** (Included in Arduino IDE)
2.  **Servo** (Included in Arduino IDE)
3.  **LiquidCrystal_I2C** (You may need to install this via Library Manager)

## 🚀 Installation & Usage

1.  **Circuit Assembly**: Connect all components according to the Pin Configuration table above.
2.  **Install Libraries**: Open Arduino IDE, go to **Tools > Manage Libraries**, search for `LiquidCrystal I2C` and install it.
3.  **Upload Code**:
    -   Connect your Arduino to the PC.
    -   Select the correct Board and Port in **Tools**.
    -   Upload `autopark.c` (or copy the content to a new `.ino` file).
4.  **Operation**:
    -   The LCD will initialize showing occupancy "0/5".
    -   **Entry**: Move an object close to the Entry Ultrasonic Sensor. If slots are free (<5), the Servo will open (90°), wait 5 seconds, and close. Count increases.
    -   **Exit**: Move an object close to the Exit Ultrasonic Sensor. The Servo will open, wait, and close. Count decreases.
    -   **Speed**: Trigger IR Sensor 1 followed by IR Sensor 2. The speed will be calculated based on the time difference and displayed on the LCD.

## 🔧 Parameters

You can adjust these constants in the code to fit your physical setup:
-   `maxDoluluk`: Maximum number of parking spots (Default: 5).
-   `sensorDistance`: Distance between the two IR sensors in meters (Default: 0.1m / 10cm). **Crucial for accurate speed calculation.**
-   `distanceThreshold`: Detection distance for ultrasonic sensors in cm (Default: 25cm).