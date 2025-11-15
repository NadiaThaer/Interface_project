# Tremaux Algorithm – Micromouse

## ✅ Objectives
- Implement Trémaux maze-solving algorithm for the Micromouse robot.
- Create at least 5 simulation test-case scenarios.
- Analyse and summarize the results and observations.
- Upload all related work and GitHub link to the Trello board.

## 🧠 Algorithm Overview
Trémaux’s algorithm marks each corridor in the maze with 0, 1, or 2 visits.
The robot always prefers unvisited corridors (mark 0). If none exist, it uses
corridors visited once (mark 1). Corridors marked twice (mark 2) are avoided.
This guarantees that the robot will eventually escape loops and dead-ends and
reach the goal in any finite maze, but it does not always give the shortest
path.

## 🧪 Test Case Scenarios
1. **Straight corridor** – Start to goal in a straight line without branches.
2. **Single junction with dead-end** – One branch leads to a dead-end, the other to the goal.
3. **Loop (cycle) maze** – The maze contains a loop that can cause infinite wandering.
4. **Multiple intersections** – Several junctions and dead-ends, similar to a real Micromouse maze.
5. **Non-shortest first path** – The first found solution is longer than the optimal path.

## 📊 Results & Observations (Short Summary)
- All test mazes are successfully solved using Trémaux’s algorithm.
- Each corridor is traversed at most twice thanks to the 0/1/2 marking rule.
- The algorithm can escape loops and dead-ends without getting stuck.
- It does not always find the shortest path, but it is simple, memory-efficient,
  and suitable for implementation on a microcontroller.
