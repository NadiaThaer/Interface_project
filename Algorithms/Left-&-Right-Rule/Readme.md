# 🌀 Left-Hand Rule & Right-Hand Rule – Micromouse Algorithms

## 🎯 Objectives
- Implement both **Left-Hand** and **Right-Hand** Rule maze-solving algorithms.
- Provide **two simulation examples** for each algorithm.
- Include **images** and **videos** stored in the `images` folder in the **main branch**.
- Keep all visuals **centered** and nicely sized.

---

# 🔵 1. Left-Hand Rule Algorithm

## 🧠 Overview
The Left-Hand Rule keeps the robot's **left side touching the wall** at all times.  
It guarantees reaching the exit in **simply-connected mazes** (no isolated walls).

---

## 🖼️ Example 1 — Left-Hand Rule

### 📸 Final Result
<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/LR_3.png" width="600"/>
</p>

### 🎬 Simulation Video
The robot follows the left wall continuously, navigating through the maze until reaching the goal. Notice how it traces every wall on its left side.

<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/LR_EX_3.gif" width="600"/>
</p>

---

## 🖼️ Example 2 — Left-Hand Rule

### 📸 Final Result
<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/LR_4.png" width="600"/>
</p>

### 🎬 Simulation Video
In this example, the left-hand rule navigates a different maze configuration, demonstrating consistent wall-following behavior.

<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/LR_EX_4.gif" width="600"/>
</p>

---

# 🔴 2. Right-Hand Rule Algorithm

## 🧠 Overview
The Right-Hand Rule is identical to Left-Hand Rule but follows the **right wall** instead.  
It explores the maze in a **mirrored pattern**.

---

## 🖼️ Example 1 — Right-Hand Rule

### 📸 Final Result
<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/RR_3.png" width="600"/>
</p>

### 🎬 Simulation Video
The robot keeps its right side against the wall, following a mirrored path compared to the left-hand rule. Both methods reach the same destination.

<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/RR_EX_3.gif" width="600"/>
</p>

---

## 🖼️ Example 2 — Right-Hand Rule

### 📸 Final Result
<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/RR_4.png" width="600"/>
</p>

### 🎬 Simulation Video
This example shows the right-hand rule in action on a different maze layout, maintaining consistent right-wall contact throughout the journey.

<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/RR_EX_4.gif" width="600"/>
</p>

---

# 📊 Results & Observations

- Both algorithms **successfully solve the maze**, but do **not guarantee the shortest path**.
- Zero memory required — simple and effective for early Micromouse development.
- Left/Right wall-following works only in **connected mazes**.
- The algorithms may take longer paths but are reliable for maze exploration.
- Performance metrics (distance, turns) may vary between left and right rules depending on maze structure.

---

