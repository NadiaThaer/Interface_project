// main.c

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "API.h"

#define MAZE_SIZE 16
#define MAX_DISTANCE 255

typedef enum { NORTH, EAST, SOUTH, WEST } Direction;

typedef struct {
    int x;
    int y;
} Cell;

// Global variables
int distances[MAZE_SIZE][MAZE_SIZE];
bool h_walls[MAZE_SIZE + 1][MAZE_SIZE]; // Horizontal walls (N/S)
bool v_walls[MAZE_SIZE][MAZE_SIZE + 1]; // Vertical walls (E/W)

Direction dir = NORTH;
Cell pos = {0, 0};

// Function prototypes
void initialize();
void floodfill(Cell goals[], int goal_count);
void update_walls();
bool has_wall(int x, int y, Direction d);
Cell best_neighbor(Cell c);
void rotate_to(Direction target);
void print_distances();


// =========================================
// =============== MAIN ====================
// =========================================
int main() {
    initialize();

    // Center goal cells
    Cell goal_cells[] = {
        {MAZE_SIZE/2 - 1, MAZE_SIZE/2 - 1},
        {MAZE_SIZE/2,     MAZE_SIZE/2 - 1},
        {MAZE_SIZE/2 - 1, MAZE_SIZE/2},
        {MAZE_SIZE/2,     MAZE_SIZE/2}
    };

    while (true) {

        update_walls();

        // Reset distances
        for (int y = 0; y < MAZE_SIZE; y++)
            for (int x = 0; x < MAZE_SIZE; x++)
                distances[y][x] = MAX_DISTANCE;

        // Run flood fill
        floodfill(goal_cells, 4);

        print_distances();

        // Check if robot reached goal
        if (distances[pos.y][pos.x] == 0) {
            fprintf(stderr, "Reached goal at (%d,%d)\n", pos.x, pos.y);
            break;
        }

        // Choose optimal neighbor
        Cell next = best_neighbor(pos);

        // Determine direction to face
        Direction desired_dir;
        if (next.x > pos.x) desired_dir = EAST;
        else if (next.x < pos.x) desired_dir = WEST;
        else if (next.y > pos.y) desired_dir = NORTH;
        else desired_dir = SOUTH;

        // Rotate
        rotate_to(desired_dir);

        // Move forward
        if (API_moveForward()) {
            pos = next;
        } else {
            // Unexpected wall → update map
            update_walls();
        }
    }

    return 0;
}


// =========================================
// ========== INITIALIZATION ===============
// =========================================
void initialize() {
    // Walls
    for (int y = 0; y <= MAZE_SIZE; y++)
        for (int x = 0; x < MAZE_SIZE; x++)
            h_walls[y][x] = false;

    for (int y = 0; y < MAZE_SIZE; y++)
        for (int x = 0; x <= MAZE_SIZE; x++)
            v_walls[y][x] = false;

    // Distances
    for (int y = 0; y < MAZE_SIZE; y++)
        for (int x = 0; x < MAZE_SIZE; x++)
            distances[y][x] = MAX_DISTANCE;

    // Outer borders
    for (int i = 0; i < MAZE_SIZE; i++) {
        h_walls[0][i] = true;              // South
        h_walls[MAZE_SIZE][i] = true;      // North
        v_walls[i][0] = true;              // West
        v_walls[i][MAZE_SIZE] = true;      // East
    }
}


// =========================================
// ============ FLOOD FILL =================
// =========================================
void floodfill(Cell goals[], int goal_count) {
    Cell queue[MAZE_SIZE * MAZE_SIZE];
    int front = 0, rear = 0;

    // Initialize goal cells to 0
    for (int i = 0; i < goal_count; i++) {
        distances[goals[i].y][goals[i].x] = 0;
        queue[rear++] = goals[i];
    }

    while (front != rear) {
        Cell c = queue[front % (MAZE_SIZE * MAZE_SIZE)];
        front++;

        int cx = c.x, cy = c.y;
        int cd = distances[cy][cx];

        // Explore four neighbors
        const int dx[4] = { 0, 1, 0, -1 };
        const int dy[4] = { 1, 0, -1, 0 };

        for (int d = 0; d < 4; d++) {
            if (has_wall(cx, cy, d)) continue;

            int nx = cx + dx[d];
            int ny = cy + dy[d];

            if (nx < 0 || ny < 0 || nx >= MAZE_SIZE || ny >= MAZE_SIZE) continue;

            if (distances[ny][nx] > cd + 1) {
                distances[ny][nx] = cd + 1;
                queue[rear % (MAZE_SIZE * MAZE_SIZE)] = (Cell){nx, ny};
                rear++;
            }
        }
    }
}


// =========================================
// ======== WALL CHECKING FUNCTIONS ========
// =========================================
bool has_wall(int x, int y, Direction d) {
    if (d == NORTH) return h_walls[y+1][x];
    if (d == SOUTH) return h_walls[y][x];
    if (d == EAST)  return v_walls[y][x+1];
    if (d == WEST)  return v_walls[y][x];
    return false;
}


// =========================================
// ======== SELECT BEST NEIGHBOR ===========
// =========================================
Cell best_neighbor(Cell c) {
    Cell best = c;
    int best_d = MAX_DISTANCE;

    const int dx[4] = { 0, 1, 0, -1 };
    const int dy[4] = { 1, 0, -1, 0 };

    for (int d = 0; d < 4; d++) {
        if (has_wall(c.x, c.y, d)) continue;

        int nx = c.x + dx[d];
        int ny = c.y + dy[d];

        if (nx < 0 || ny < 0 || nx >= MAZE_SIZE || ny >= MAZE_SIZE) continue;

        if (distances[ny][nx] < best_d) {
            best_d = distances[ny][nx];
            best.x = nx;
            best.y = ny;
        }
    }

    return best;
}


// =========================================
// ============ ROTATION LOGIC =============
// =========================================
void rotate_to(Direction target) {
    int diff = (target - dir + 4) % 4;

    if (diff == 1)
        API_turnRight();
    else if (diff == 2) {
        API_turnRight();
        API_turnRight();
    }
    else if (diff == 3)
        API_turnLeft();

    dir = target;
}


// =========================================
// ============ WALL UPDATING ==============
// =========================================
void update_walls() {
    // FRONT
    if (API_wallFront()) {
        if (dir == NORTH) h_walls[pos.y+1][pos.x] = true;
        else if (dir == SOUTH) h_walls[pos.y][pos.x]   = true;
        else if (dir == EAST)  v_walls[pos.y][pos.x+1] = true;
        else if (dir == WEST)  v_walls[pos.y][pos.x]   = true;
    }

    // LEFT
    if (API_wallLeft()) {
        if (dir == NORTH) v_walls[pos.y][pos.x]   = true;
        else if (dir == SOUTH) v_walls[pos.y][pos.x+1] = true;
        else if (dir == EAST)  h_walls[pos.y+1][pos.x] = true;
        else if (dir == WEST)  h_walls[pos.y][pos.x]   = true;
    }

    // RIGHT
    if (API_wallRight()) {
        if (dir == NORTH) v_walls[pos.y][pos.x+1] = true;
        else if (dir == SOUTH) v_walls[pos.y][pos.x] = true;
        else if (dir == EAST)  h_walls[pos.y][pos.x] = true;
        else if (dir == WEST)  h_walls[pos.y+1][pos.x] = true;
    }

    // Update simulator
    if (h_walls[pos.y+1][pos.x]) API_setWall(pos.x, pos.y, 'n');
    if (h_walls[pos.y][pos.x])   API_setWall(pos.x, pos.y, 's');
    if (v_walls[pos.y][pos.x+1]) API_setWall(pos.x, pos.y, 'e');
    if (v_walls[pos.y][pos.x])   API_setWall(pos.x, pos.y, 'w');
}


// =========================================
// ======= SHOW DISTANCE FIELD =============
// =========================================
void print_distances() {
    for (int y = MAZE_SIZE - 1; y >= 0; y--) {
        for (int x = 0; x < MAZE_SIZE; x++) {
            char txt[5];
            sprintf(txt, "%d", distances[y][x]);
            API_setText(x, y, txt);
        }
    }
}
