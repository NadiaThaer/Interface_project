#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "API.h"
#define MAZE_SIZE 16
typedef enum { NORTH, EAST, SOUTH, WEST } Direction;
typedef struct {
    int x;
    int y;
} Cell;
Direction dir = NORTH;
Cell pos = {0, 0};
// Function prototypes
void rotate_left();
void rotate_right();
void rotate_back();
void move_forward();
void right_hand_rule_step();
void update_walls();
// ===========================
// ========= MAIN ============
// ===========================
int main() {
    // Color the starting position green
    API_setColor(0, 0, 'G');
    
    while (true) {
        update_walls();
        // stop when reaching the center
        if ((pos.x == 7 || pos.x == 8) && (pos.y == 7 || pos.y == 8)) {
            break;
        }
        right_hand_rule_step();
    }
    return 0;
}
// =====================================
// ========== RIGHT HAND RULE ==========
// =====================================
void right_hand_rule_step() {
    // 1) turn RIGHT if no wall
    if (!API_wallRight()) {
        rotate_right();
        move_forward();
        return;
    }
    // 2) otherwise go FORWARD if free
    if (!API_wallFront()) {
        move_forward();
        return;
    }
    // 3) otherwise turn LEFT if free
    if (!API_wallLeft()) {
        rotate_left();
        move_forward();
        return;
    }
    // 4) all blocked → turn back
    rotate_back();
    move_forward();
}
// =====================================
// =========== MOVEMENT ================
// =====================================
void move_forward() {
    if (API_moveForward()) {
        if (dir == NORTH) pos.y++;
        else if (dir == SOUTH) pos.y--;
        else if (dir == EAST)  pos.x++;
        else if (dir == WEST)  pos.x--;
        
        // Color the new position green
        API_setColor(pos.x, pos.y, 'G');
    }
}
void rotate_left() {
    API_turnLeft();
    dir = (dir + 3) % 4;
}
void rotate_right() {
    API_turnRight();
    dir = (dir + 1) % 4;
}
void rotate_back() {
    API_turnRight();
    API_turnRight();
    dir = (dir + 2) % 4;
}
// =====================================
// ============ STORE WALLS ============
// =====================================
void update_walls() {
    if (API_wallFront()) API_setWall(pos.x, pos.y,
        dir == NORTH ? 'n' : dir == SOUTH ? 's' :
        dir == EAST  ? 'e' : 'w');
    if (API_wallLeft()) API_setWall(pos.x, pos.y,
        dir == NORTH ? 'w' : dir == SOUTH ? 'e' :
        dir == EAST  ? 'n' : 's');
    if (API_wallRight()) API_setWall(pos.x, pos.y,
        dir == NORTH ? 'e' : dir == SOUTH ? 'w' :
        dir == EAST  ? 's' : 'n');
}