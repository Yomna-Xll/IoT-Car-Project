# 🚗 Arduino Smart Obstacle Avoidance Robot with Bluetooth Control

An Arduino-based smart robot car that can be controlled remotely using a mobile phone via Bluetooth. The robot supports two operating modes: Manual Mode and Automatic Mode, allowing it to move and avoid obstacles intelligently.

## ✨ Features

- **Bluetooth Control:** Control the robot using a mobile phone.
- **Two Operating Modes:**
  - **Manual Mode:** Control the robot's movement using mobile commands, with automatic obstacle avoidance.
  - **Automatic Mode:** The robot moves autonomously and avoids obstacles without user intervention.
- **Obstacle Detection:** Uses two ultrasonic sensors (front and rear) to detect obstacles in both directions.
- **Smart Direction Selection:** A servo motor rotates the front ultrasonic sensor to measure distances on the right and left sides and select the clearer path.
- **Speed Control:** Increase or decrease the robot's speed while operating.
- **Movement Continuity:** The robot resumes its previous movement direction after completing a turn.

## 🧰 Hardware Components

| Component | Quantity | Description |
|---|---:|---|
| Arduino Uno / Nano | 1 | Main microcontroller |
| L298N Motor Driver | 1 | Controls the DC motors |
| DC Motors with Wheels | 2 or 4 | Robot movement |
| HC-SR04 Ultrasonic Sensors | 2 | Front and rear obstacle detection |
| SG90 Servo Motor | 1 | Rotates the front sensor |
| HC-05 / HC-06 Bluetooth Module | 1 | Wireless communication |
| Batteries, Jumper Wires & Breadboard | - | Power and connections |

## 🔌 Pin Connections

### 1. Motor Driver

| Arduino Pin | Motor Driver Pin |
|---|---|
| 11 | ENA |
| 10 | IN1 |
| 9 | IN2 |
| 8 | IN3 |
| 7 | IN4 |
| 6 | ENB |

### 2. Ultrasonic Sensors

| Sensor | TRIG | ECHO |
|---|---|---|
| Front Sensor | 4 | 5 |
| Rear Sensor | A0 | A1 |

### 3. Servo Motor

| Servo Pin | Arduino Pin |
|---|---|
| Signal | 12 |

### 4. Bluetooth Module

| Bluetooth Module | Arduino Pin |
|---|---|
| TX | 2 |
| RX | 3 |

**Note:** Bluetooth connections are crossed:
- Bluetooth TX → Arduino Pin 2 (RX).
- Bluetooth RX → Arduino Pin 3 (TX).

## 📱 Bluetooth Control Commands

The robot receives single-character commands through a Bluetooth controller application, such as Bluetooth Serial Controller.

| Command | Function | Mode |
|---|---|---|
| `A` | Switch to Automatic Mode | Both |
| `M` | Switch to Manual Mode and stop the robot | Both |
| `+` | Increase speed by 25 | Both |
| `-` | Decrease speed by 25 | Both |
| `F` | Move Forward | Manual |
| `B` | Move Backward | Manual |
| `R` | Turn Left, then resume the previous movement | Manual |
| `L` | Turn Right, then resume the previous movement | Manual |
| `S` | Stop the robot | Manual |

**Important:** The `L` and `R` commands are intentionally reversed in the code because the actual turning directions were inverted during testing. If your motor connections produce different directions, you may need to swap the commands or the `turnLeft()` and `turnRight()` functions.

## ⚙️ How It Works

### 🕹️ Manual Mode

In Manual Mode, the user controls the robot through Bluetooth commands.

- The robot executes movement commands directly.
- When moving forward, if the front sensor detects an obstacle closer than `25 cm`, the robot automatically avoids it and then resumes moving forward.
- When moving backward, if the rear sensor detects an obstacle, the robot performs a short turn to change its direction before continuing backward.

### 🤖 Automatic Mode

In Automatic Mode, the robot moves forward autonomously and continuously monitors its surroundings.

When an obstacle is detected, the robot performs the following steps:

1. Stops for half a second.
2. Rotates the servo motor to measure distances on the right and left sides.
3. Moves backward briefly.
4. Turns toward the direction with the greater measured distance.
5. Continues moving forward.

### 📏 Distance Measurement

The HC-SR04 ultrasonic sensors measure distance by sending ultrasonic pulses and calculating the time required for the echo to return.

The distance is calculated using the following formula:

`Distance (cm) = (Duration × 0.034) / 2`

- `Duration`: Time taken by the ultrasonic pulse to return.
- `0.034`: Speed of sound in cm/µs.
- Division by 2 accounts for the outgoing and returning signal.

**Timeout Handling:**

The sensor uses a timeout of `30 milliseconds`. If no echo is received within this period, the function returns `200 cm`, indicating that the path is considered clear.

## 🛠️ Adjustable Parameters

The following parameters can be modified in the source code:

| Parameter | Default Value | Description |
|---|---:|---|
| `speedVal` | 150 | Initial motor speed (100–255) |
| `turnTime` | 400 ms | Duration of the turning operation |
| `obstacleDistance` | 25 cm | Minimum distance for obstacle detection |

### Servo Motor Angles

| Direction | Angle |
|---|---:|
| Right | 20° |
| Center | 90° |
| Left | 160° |

## 🚀 Getting Started

Follow these steps to set up and run the project:

1. **Connect the Hardware:** Connect all components according to the pin connection tables above.
2. **Open Arduino IDE:** Open `IoT-Car-Project.ino`.
3. **Install Required Libraries:** Make sure the following libraries are available:
   - `Servo.h`
   - `SoftwareSerial.h`
4. **Configure the Board:** Select the correct Arduino board and COM port.
5. **Upload the Code:** Upload the program to the Arduino board.

   **Note:** If uploading fails, disconnect the Bluetooth module's RX and TX wires temporarily and try again.

6. **Pair the Bluetooth Module:** Pair your mobile phone with the HC-05 or HC-06 module. The default password is usually `1234` or `0000`.
7. **Open a Bluetooth Application:** Use an application such as Serial Bluetooth Terminal or Bluetooth Serial Controller.
8. **Send Commands:** Configure the application buttons according to the Bluetooth commands table.
9. **Start the Robot:** Once connected, the robot sends a `RESET` message to indicate that the Bluetooth communication is working.

## 📂 Project Structure

```text
IoT-Car-Project/
│
├── IoT-Car-Project.ino
└── README.md
```

## 👥 Team Members

1. Youssef Tarek El-Mansy
2. Mohamed Salah El-Saeed
3. Ahmed El-Shabrawy Mohamed Abdelsalam
4. Omar Rafiq Abdo Ammar
5. Mohamed Abdelhamid Mostafa Aita
6. Yomna Ibrahim Abdelrazek
7. Hoda Yasser Mahmoud El Awady
8. Amany El-Sayed Mohamed
9. Alaa El-Sayed Helmy El-Sayed



---

⭐ If you find this project interesting, consider giving the repository a Star!