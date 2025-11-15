# 🌀 Left-Hand Rule & Right-Hand Rule – Micromouse Algorithms

## 🎯 Objectives
- Implement both **Left-Hand** and **Right-Hand** Rule maze-solving algorithms.
- Provide **two simulation examples** for each algorithm.
- Include **images** and **videos** stored in the `images` folder in the **main branch**.
- Keep all visuals **centered** and nicely sized.

---

# 🔵 1. Left-Hand Rule Algorithm

## 🧠 Overview
The Left-Hand Rule keeps the robot’s **left side touching the wall** at all times.  
It guarantees reaching the exit in **simply-connected mazes** (no isolated walls).

---

## 🖼️ Example 1 — Left-Hand Rule

<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/LR_3.png" width="420"/>
</p>

<p align="center">
  <video width="600" controls>
    <source src="https://raw.githubusercontent.com/NadiaThaer/Interface_project/main/images/LR_EX_3.mp4" type="video/mp4">
  </video>
</p>

---

## 🖼️ Example 2 — Left-Hand Rule

<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/LR_4.png" width="420"/>
</p>

<p align="center">
  <a href="VIDEO_LINK_HERE">🎥 Click here to watch Example 2</a>
</p>

---

# 🔴 2. Right-Hand Rule Algorithm

## 🧠 Overview
The Right-Hand Rule is identical to Left-Hand Rule but follows the **right wall** instead.  
It explores the maze in a **mirrored pattern**.

---

## 🖼️ Example 1 — Right-Hand Rule

<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/RR_3.png" width="420"/>
</p>

<p align="center">
  <a href="VIDEO_LINK_HERE">🎥 Click here to watch Example 1</a>
</p>

---

## 🖼️ Example 2 — Right-Hand Rule

<p align="center">
  <img src="https://github.com/NadiaThaer/Interface_project/blob/main/images/RR_4.png" width="420"/>
</p>

<p align="center">
  <a href="VIDEO_LINK_HERE">🎥 Click here to watch Example 2</a>
</p>

---

# 📊 Results & Observations
- Both algorithms **successfully solve the maze**, but do **not guarantee the shortest path**.
- Zero memory required — simple and effective for early Micromouse development.
- Left/Right wall-following works only in **connected mazes**.

---


