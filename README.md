# Smart Voice Control AI Robot 🤖🎙️

An Arduino-based mobile robot controlled through spoken commands from a Python voice interface. This advanced release adds ultrasonic obstacle protection and optional IR line-following mode.

> Project status: software and documentation are uploaded. Sensor behaviour must be verified with the actual modules and wiring before a live demonstration. Educational prototype only.

![Robot project](ai%20robo.jpg)

## What's new in this advanced version?

| Area | Earlier version | Advanced version |
|---|---|---|
| Voice control | One-time command capture | Continuous listening loop |
| Movement | Basic movement example | Forward, backward, left, right and stop |
| Obstacle sensing | Not implemented | HC-SR04 front distance check |
| Line tracking | Not implemented | Optional two-IR-sensor line-follow mode |
| Code quality | Basic example | Modular motor functions, configurable serial port and error handling |
| Documentation | Short overview | Pin map, setup, architecture, limitations and test checklist |

## Main features
- Python voice-to-text command recognition.
- HC-05 Bluetooth serial communication.
- L298N motor control for a two-motor chassis.
- HC-SR04 front obstacle detection.
- Optional two-channel IR line-following mode.
- Stop command and stop-on-exit behaviour in Python.

## System architecture
```text
Voice / Microphone -> Python Speech Recognition -> Command Mapping
        -> HC-05 Bluetooth -> Arduino UNO -> L298N -> DC Motors
                                      -> HC-SR04 + IR sensors
```

## Hardware
- Arduino UNO (or compatible 5 V board)
- HC-05 Bluetooth module
- L298N dual motor driver
- Two DC geared motors and robot chassis
- HC-SR04 ultrasonic distance sensor
- Two digital-output IR line sensors (optional)
- Suitable low-voltage battery pack and jumper wires

## Pin connection reference

| Module | Signal | Arduino pin |
|---|---|---:|
| HC-05 | TXD to Arduino RX | D2 |
| HC-05 | RXD from Arduino TX (level shift) | D3 |
| L298N | IN1, IN2 | D5, D6 |
| L298N | IN3, IN4 | D9, D10 |
| HC-SR04 | TRIG, ECHO | D11, D12 |
| Left IR sensor | OUT | A0 |
| Right IR sensor | OUT | A1 |
| All modules | GND | Common GND |

Important: Never power motors from the Arduino 5 V pin. Use a suitable motor supply, connect grounds together, and check every module voltage rating. HC-05 RX on common breakout boards may not tolerate 5 V; use a suitable divider or level shifter.

## Software setup
1. Install Arduino IDE, open robot.ino, select the correct board and USB port, then upload.
2. Install Python 3.10+.
3. Create and activate a virtual environment, then run: pip install -r requirements.txt
4. Set ROBOT_PORT to your Bluetooth serial port (for example COM3 on Windows).
5. Run python voice.py.

Speech recognition uses Google's online service and requires internet access. Bluetooth serial communication is separate from speech recognition.

## Voice commands

| Spoken phrase | Command | Action |
|---|---|---|
| forward / move ahead | F | Move forward if path is clear |
| backward / reverse | B | Move backward |
| left / turn left | L | Turn left |
| right / turn right | R | Turn right |
| stop / halt | S | Stop |
| line mode / follow line | A | Enable IR line-follow mode |

## Operating modes
- Voice mode: Python listens and sends one-character commands.
- Line mode: send A to enable the two-IR-sensor line-following mode; send S to exit.
- Obstacle protection: forward movement is blocked when the HC-SR04 reports an object closer than 20 cm. Invalid readings are treated conservatively.

## Repository structure
```text
.
├── README.md
├── robot.ino
├── voice.py
├── requirements.txt
├── .gitignore
├── LICENSE
├── ai robo.jpg
├── voice-control-robot.jpg
├── ckt1.png
└── docs/
    ├── PROJECT_OVERVIEW.md
    └── TEST_CHECKLIST.md
```

## Known limitations
- Fixed command mapping is used; no large language model runs on the robot.
- HC-SR04 only monitors its forward field of view.
- IR line tracking depends on floor contrast, sensor height and module polarity.
- No wheel encoders or closed-loop speed control are included.
- DHT11, MPU6050, camera vision, GPS and cloud dashboard are future extensions, not implemented features in this release.

## Future roadmap
- ESP32 Wi-Fi dashboard and live telemetry
- DHT11 temperature/humidity monitoring
- MPU6050 tilt/orientation monitoring
- Wheel encoders for measured speed and distance
- Camera-based object recognition
- Offline speech recognition

## Safety notes
Use only a supervised, low-voltage tabletop prototype. Keep wheels clear during first tests, secure loose wires, keep hands away from moving parts, and disconnect power before rewiring. Do not use around stairs, roads, people, pets or fragile objects.

## Author
Satya Shankar Yadav — B.Tech Electronics & Communication Engineering

## License
MIT — see LICENSE.