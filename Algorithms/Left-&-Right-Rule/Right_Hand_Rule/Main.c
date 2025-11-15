//Nadia Shaikh 
//Time Complixty O(1)

#include "API.h"
#include <stdio.h>

//store the robots direction in enmu
typedef enum { NORTH, EAST, SOUTH, WEST } Dir;

/**
X,y tracking Robot Position
*/
int x = 0, y = 0;
Dir dir = NORTH;

/*
Direction Helpers
*/
Dir leftDir(Dir d)  { return (d == NORTH) ? WEST  : (d - 1); }
Dir rightDir(Dir d) { return (d == WEST)  ? NORTH : (d + 1); }
Dir backDir(Dir d)  { return (d == NORTH || d == EAST) ? (d + 2) : (d - 2); }

/* turning (updates only dir) */
void turnLeft() {
    API_turnLeft();
    dir = leftDir(dir);
}

void turnRight() {
    API_turnRight();
    dir = rightDir(dir);
}

void turnAround() {
    API_turnRight();
    API_turnRight();
    dir = backDir(dir);
}

/* move forward and update position */
void forward() {
    API_moveForward();

    if (dir == NORTH) y++;
    else if (dir == EAST) x++;
    else if (dir == SOUTH) y--;
    else if (dir == WEST) x--;

    fprintf(stderr, "(%d,%d)\n", x, y);
}

// ----------------------------------------------------------RIGHT-HAND rule---------------------------------------------------------
/*
Right-hand rule priority:

1- If no wall on the RIGHT → turn right and move.
2- Else if no wall in FRONT → move forward.
3- Else if no wall on the LEFT → turn left and move.
4- Else → dead end → turn around.
*/
void rightHandStep() {

    //Check right
    if (!API_wallRight()) {
        turnRight();
        forward();
        return;
    }

    //Check forward
    if (!API_wallFront()) {
        forward();
        return;
    }

    //Check left
    if (!API_wallLeft()) {
        turnLeft();
        forward();
        return;
    }

    //Dead end → turn around
    turnAround();
}

// MAIN LOOP
int main() {

    while (1) {

        API_setColor(x, y, 'G'); // mark visited cell

        // check goal (center 4 cells)
        if ((x == 7 || x == 8) && (y == 7 || y == 8)) {
            API_setColor(x, y, 'R');
            fprintf(stderr, "GOAL!\n");
            break;
        }

        rightHandStep();   
    }

    return 0;
}
