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
These return the direction after turning:

Turning left moves backwards in the enum (N→W→S→E).

Turning right moves forward in the enum.

Turning around adds 2.

Very fast (O(1)).

*/
Dir leftDir(Dir d)  { return (d == NORTH) ? WEST  : (d - 1); }
Dir rightDir(Dir d) { return (d == WEST)  ? NORTH : (d + 1); }
Dir backDir(Dir d)  { return (d == NORTH || d == EAST) ? (d + 2) : (d - 2); }

/* turning (updates only dir)
These functions:

Physically turn the robot using the API.

Update dir to keep direction correct.
*/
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

/*Ultra-fast forward movement
When the robot goes forward, its (x, y) changes based on the direction.

Example:

Facing NORTH → y increases

Facing EAST → x increases

So the robot always knows where it is inside the maze.
*/
void forward() {
    API_moveForward();

    if (dir == NORTH) y++;
    else if (dir == EAST) x++;
    else if (dir == SOUTH) y--;
    else if (dir == WEST) x--;

    fprintf(stderr, "(%d,%d)\n", x, y);
}

// ----------------------------------------------------------LEFT-HAND rule---------------------------------------------------------
/*
The rule order:

1- If no wall on the left → turn left and move.

2- Else if no wall in front → move forward.

3- Else if no wall on the right → turn right and move.

4- Else → dead end → turn around.

This ensures the robot always “keeps its left hand on the wall.
*/
void leftHandStep() {

    //Check left
    if (!API_wallLeft()) {
        turnLeft();
        forward();
        return;
    }

    //Check forward
    if (!API_wallFront()) {
        forward();
        return;
    }

    //Check right
    if (!API_wallRight()) {
        turnRight();
        forward();
        return;
    }

    //Dead end → turn around
    turnAround();
}

// MAIN LOOP
int main() {

    while (1) {

        API_setColor(x, y, 'G'); // fast marking

        // check goal (center 4 cells)
        if ((x == 7 || x == 8) && (y == 7 || y == 8)) {
            API_setColor(x, y, 'R');
            fprintf(stderr, "GOAL!\n");
            break;
        }

        leftHandStep();
    }

    return 0;
}
