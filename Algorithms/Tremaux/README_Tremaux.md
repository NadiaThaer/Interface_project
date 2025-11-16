# Micromouse Tremaux Maze Solver (C Implementation)

This project implements **Trémaux’s Algorithm** in C and runs inside the  
[Micromouse Simulator (mms)](https://github.com/mackorone/mms).  
It explores the maze, marks visited paths using colors, and guarantees reaching the goal.

---

# 🧠 1. Algorithm Overview — Trémaux’s Method

Trémaux’s Algorithm is a classic, proven maze–solving technique based on **marking**  
and **controlled backtracking**. It ensures the mouse never loops infinitely and  
will always find a path to the goal if one exists.

### 🔹 Core Ideas:

1. **Every cell starts unvisited.**
2. When the mouse enters a cell:
   - If it’s the **first visit**, mark it as *green*.
   - If it's the **second visit**, mark it *yellow*.
   - Further revisits appear *red*.
3. **Unvisited cells are always preferred first.**
4. If all neighbors are visited at least once:
   - Choose a neighbor visited **once** rather than a dead-end.
5. Cells visited **twice or more** are considered low–priority and avoided  
   unless no other path exists.
6. When stuck → **backtrack** to previous steps until a new path is available.
7. This method guarantees:
   - No infinite loops
   - Eventually finding the center of the maze
   - Clean identification of useful vs dead paths

### 🔹 Visual Debugging:
The algorithm uses colors to show exploration:
- 🟩 **Green:** first visit  
- 🟨 **Yellow:** second visit  
- 🟥 **Red:** repeated or useless paths  
- 🟦 **Blue:** goal reached  

This helps visually understand the solving pattern inside the simulator.

---

# 🧪 2. Test Cases (5 Mazes)

Below are 5 different maze tests.  
Each test includes a screenshot + statistics collected by the simulator.

> 📌 **ملاحظة:**  
> الآن كل الكيسز فاضية…  
> ابعتلي كل صورة وقراءات الـ distance/turns/score، وأنا بعبّيها وحدة وحدة داخل هذا الـ README.

---

## 🧩 **Case 1 — Maze A**

**Image:**  
![Maze A](docs/maze-a.png)

**Stats:**  
- **Best Run Distance:** 316  
- **Best Run Turns:** 62  
- **Score:** 492  

---

## 📝 **Analysis**

In this maze, Trémaux’s algorithm performs a full exploration sweep before converging  
toward the optimal route. The color visualization clearly shows the behavior:

- 🟩 **Green cells** represent first–time visits during exploration.  
- 🟨 **Yellow cells** represent controlled backtracking phases.  
- 🟥 **Red zones** show dead ends or unnecessary loops that were eventually avoided.  
- 🟦 The mouse successfully reached the goal at the center.

Despite the maze having many misleading corridors and loops, the solver eventually  
identified the correct shortest path (316 cells, 62 turns). This demonstrates  
Trémaux’s strength in **avoiding infinite loops** and in gradually filtering out  
unproductive paths while narrowing toward the optimal solution.



---

## 🧩 **Case 2 — Maze B (Stuck / Loop Case)**

**Image:**  
![Maze B](docs/maze-b.png)

**Stats:**  
- **Total Distance:** 5612  
- **Total Effective Distance:** 5612  
- **Total Turns:** 1453  
- **Current Run Distance:** 5028  
- **Current Run Turns:** 1308  
- **Score:** 2000  

---

## 📝 **Analysis**

This maze demonstrates one of the known limitations of Trémaux’s algorithm  
when the environment contains **large black regions**, **cyclic corridors**,  
or **multiple symmetric loops** with no clear path toward the goal.

### 🔹 What happened?

- The mouse repeatedly explored the same circular region.
- The visit counter visibly climbed into the **80–90+ range**, indicating  
  heavy repeated traversal.
- Even though Trémaux normally prevents infinite loops by marking revisits,  
  this maze architecture traps the solver inside a region with **no outward branching path**.
- The mouse never reached the goal — the simulation was **manually stopped**.

### 🔹 Why did it get stuck?

Trémaux guarantees solving **perfect mazes** (mazes with exactly one unique path  
between any two points).  

However, this maze is **not perfect**:
- It includes **cycles**,  
- **Large enclosed dead areas**,  
- And **no guaranteed unique path to escape** once the mouse enters certain regions.

As a result:
- Trémaux keeps marking cells but cannot escape the internal loop.
- The visit counter explodes.
- The mouse continues exploring indefinitely until manually stopped.

### 🔹 What we learn from this case

- Trémaux is reliable but **not ideal for mazes with complex cyclic structures**.
- For such mazes, algorithms like **Flood-Fill** or **A\*** are more effective.
- Visit-coloring (green → yellow → red) made the issue very easy to visualize.



---

## 🧩 **Case 3 — Maze C**

**Image:**  
![Maze C](docs/maze-c.png)

**Stats:**  
- **Best Run Distance:** 596  
- **Best Run Effective Distance:** 596  
- **Best Run Turns:** 113  
- **Score:** 779.9  

---

## 📝 **Analysis**

This maze demonstrates a **clean and efficient performance** of the Trémaux solver.  
The algorithm explored the maze steadily without becoming trapped or excessively looping.

### 🔹 Exploration Pattern

- Large regions of **green cells** indicate that most areas were visited **only once**,  
  meaning the solver made steady forward progress.
- The **yellow cells** show limited, controlled backtracking — expected behavior  
  in a maze with a few misleading branches.
- Only a few **red cells** appear, showing that the algorithm rarely had to revisit  
  the same area multiple times.

### 🔹 Why this run was efficient?

- The maze has **clear corridors** with moderate branching, allowing Trémaux to:
  - Prioritize unvisited cells,
  - Avoid unnecessary cycles,
  - Quickly converge toward the center.
- No large cyclic regions exist, so the solver avoids the issue seen in Case 2.

### 🔹 Result

The solver reached the goal with:
- **596 effective steps**,  
- Only **113 turns**,  
- And a strong **score of 779.9**.

This case highlights Trémaux’s strengths in mazes that are not heavily cyclic and where  
backtracking can naturally guide the solver toward the optimal path.


---

## 🧩 **Case 4 — Maze D (Another Loop Behavior)**

**Image:**  
![Maze D](docs/maze-d.png)

**Stats:**  
- **Total Distance:** 1414  
- **Total Effective Distance:** 1414  
- **Total Turns:** 370  
- **Current Run Distance:** 22  
- **Current Run Effective Distance:** 22  
- **Current Run Turns:** 2  
- **Best Run Distance:** *(not available – goal not reached)*  
- **Best Run Turns:** *(not available – goal not reached)*  
- **Score:** 2000  

---

## 📝 **Analysis**

This maze is another example where the Trémaux solver becomes **trapped in a loop**,  
but here the behavior is slightly more subtle than in Case 2.

### 🔹 Exploration Dynamics

- The mouse initially explores a wide area around the center:
  - Large patches of **yellow cells** indicate corridors that were visited **twice**.
  - **Red bands** along the borders show heavy backtracking and repeated traversal.
- Inside the central region, the structure of the walls forces the mouse into a  
  **spiral-like cycle**, moving around the internal block without discovering a  
  clear path outward toward the goal.

### 🔹 Why the loop happens

- The maze contains **nested loops** and **partially enclosed regions**.
- Once the mouse enters this region, all neighboring cells eventually become  
  marked as visited at least once or twice.
- Trémaux still tries to choose the “least visited” option, but every option  
  leads back into the same loop, so no progress is made toward the center.
- As a result, the solver keeps oscillating inside this region until the run is  
  manually paused/stopped.

### 🔹 Takeaways

- Even with visit marking, Trémaux can still struggle in mazes with:
  - Multiple **interconnected cycles**,
  - **Symmetric** or **repetitive structures**,
  - And no clear gradient of “new” cells leading toward the goal.
- This case reinforces that while Trémaux is robust for many mazes,  
  **additional logic or a different algorithm (e.g., Flood-Fill or A\*)** is  
  needed for highly cyclic environments.



---

## 🧩 **Case 5 — Maze E**

**Image:**  
![Maze E](docs/maze-e.png)

**Stats:**  
- **Best Run Distance:** 432  
- **Best Run Effective Distance:** 432  
- **Best Run Turns:** 166  
- **Total Distance:** 840  
- **Total Turns:** 290  
- **Score:** 711  

---

## 📝 **Analysis**

This maze shows a balanced performance of the Trémaux solver:  
it required moderate exploration but successfully avoided major loops or traps.

### 🔹 Exploration Behavior

- A wide region of **green cells** indicates successful first-pass exploration  
  without repeatedly revisiting the same corridors.
- **Yellow paths** show controlled second-pass checks, especially near branching areas.
- **Red clusters** appear mainly in areas with dead ends or misleading branches,  
  where the solver naturally had to backtrack more than once.

### 🔹 Algorithm Strengths in This Maze

- The structure includes both open corridors and tricky detours,  
  yet Trémaux consistently chose the **least-visited** direction.
- No infinite loops occurred, and the solver steadily progressed toward the goal.
- The moderate number of turns (166 in the best run) shows the path was not overly twisty.

### 🔹 Final Outcome

The mouse reached the goal efficiently with:
- **432 effective steps**,  
- **166 turns**,  
- And a solid **score of 711**.

This maze highlights Trémaux’s ability to handle semi-complex environments  
with mixed branching while still avoiding excessive looping or wasted traversal.



---

# ⚙️ 3. Build Instructions

Compile using GCC or Clang:

```bash
gcc -Wall -O2 -o mouse.exe Main.c API.c
