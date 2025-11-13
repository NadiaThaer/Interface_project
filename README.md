# Micromouse Robot Project 🤖
## 🧭 Overview
This project is about designing and building an autonomous **Micromouse robot** that can navigate a **16x16 maze** and find the shortest path from the corner to the center without any external control.  
The robot uses sensors and a **flood-fill algorithm** to explore, map, and solve the maze efficiently.
---
## 🎯 Objectives
- Build a small and low-cost robot (**under 20x20x20 cm**, **$200 limit**).  
- Ensure full autonomy — no external help during operation.  
- Integrate **mechanical, electrical, and software** systems.  
- Use sensors to detect walls and plan the best route to the goal.
---
## ⚙️ Hardware Components
### 🧠 Microcontroller – ESP32
![ESP32](images/esp32.jpg)
- Main controller that processes sensor data and controls motor actions.
- Provides Wi-Fi and Bluetooth support for easy programming and debugging.
---
### ⚡ DC Motors with Encoders
![DC Motors with Encoders](images/dc-motors.jpg)
- Two DC motors move the robot and measure distance through encoders.
- Provide accurate speed and position control.
---
### 🛞 2 DC Wheels + 1 Ball Caster
![Wheels and Caster](images/wheels-caster.jpg)
- Two powered wheels control motion.
- One ball caster keeps balance and allows smooth turns.
---
### 🔌 H-Bridge Motor Driver – L298N
![L298N Driver](images/H-Bridge Motor Driver – L298N.jpg)
- Controls the direction and speed of both motors.  
- Connects the ESP32 to the motors safely.
---
### 📡 Infrared (IR) Sensors
![IR Sensors](images/Infrared (IR) Sensors.jpg)
- Detect walls and obstacles by measuring reflected infrared light.  
- Used for close-range wall following.
---
### 🔦 LIDAR (VL53L0X) Sensor
![LIDAR Sensor](images/LIDAR (VL53L0X) Sensor.jpg)
- Measures accurate distances using laser light.  
- Helps the robot map and identify open paths in the maze.
---
### 🔋 Voltage Regulator
![Voltage Regulator](images/Voltage Regulator.jpg)
- Keeps the power stable for all components.  
- Protects sensors and microcontroller from voltage drops.
---
### 🔋 9V DC Battery
![9V Battery](images/battery.jpg)
- Main power supply for the entire system.  
- Lightweight and easy to replace.
---
### 💻 Printed Circuit Board (PCB)
![PCB](images/pcb.jpg)
- Connects all components neatly and securely.  
- Reduces noise and wiring problems.
---
## 💡 Software & Algorithm
- **Algorithm:** Flood-Fill for maze exploration and shortest path finding.  
- **Programming Environment:** Arduino IDE (for ESP32).  
- **Simulation Tool:** TinkerCAD for design and testing.  
- The robot maps walls, updates paths, and moves intelligently.
---
## 🧩 Design Process
1. Design and simulate robot structure in **TinkerCAD**.  
2. Assemble hardware and test connections on the **PCB**.  
3. Program ESP32 to control sensors and motors.  
4. Test movement, wall detection, and maze-solving performance.
---
## 🚀 Performance
The robot can:
- Move and detect walls independently.  
- Map the maze using sensor data.  
- Find and follow the **shortest path** to the center efficiently.  
---
## 👥 Team Members
- **Nadia Shaikh** (1210021)  
- **Rasha Daoud** (1210382)  
- **Abdalkarim Dwikat** (1210288)  
- **Baha Abu Khalil** (1210442)
---
## 👨‍🏫 Instructor
**Dr. Wasel Ghanem**  
Faculty of Engineering and Technology  
Birzeit University  
---
## 📅 Date
**October 29, 2025**
---
