#include <stdio.h>
#include <stdbool.h>
#include "API.h"

#define MAX_SIZE 32

typedef enum {
    NORTH = 0,
    EAST  = 1,
    SOUTH = 2,
    WEST  = 3
} Direction;


static int visits[MAX_SIZE][MAX_SIZE];


static int curX = 0, curY = 0;
static int prevX = -1, prevY = -1;
static Direction dir = NORTH;



static Direction rotate_left(Direction d)  { return (Direction)((d + 3) % 4); }
static Direction rotate_right(Direction d) { return (Direction)((d + 1) % 4); }
static Direction rotate_back(Direction d)  { return (Direction)((d + 2) % 4); }

static void dir_to_delta(Direction d, int *dx, int *dy) {
    switch (d) {
        case NORTH: *dx = 0;  *dy = 1;  break;
        case EAST:  *dx = 1;  *dy = 0;  break;
        case SOUTH: *dx = 0;  *dy = -1; break;
        case WEST:  *dx = -1; *dy = 0;  break;
    }
}



static void do_turn_left(void) {
    API_turnLeft();
    dir = rotate_left(dir);
}

static void do_turn_right(void) {
    API_turnRight();
    dir = rotate_right(dir);
}

static void do_turn_back(void) {
    API_turnRight();
    API_turnRight();
    dir = rotate_back(dir);
}

static void do_step_forward(void) {
    int dx = 0, dy = 0;
    dir_to_delta(dir, &dx, &dy);

    prevX = curX;
    prevY = curY;

    API_moveForward();

    curX += dx;
    curY += dy;
}



static void enter_cell(void) {
    if (curX < 0 || curX >= MAX_SIZE || curY < 0 || curY >= MAX_SIZE)
        return;

    visits[curX][curY]++;

    char color = 'r';
    if (visits[curX][curY] == 1)      color = 'g';
    else if (visits[curX][curY] == 2) color = 'y';

    API_setColor(curX, curY, color);

    char buf[4];
    snprintf(buf, sizeof(buf), "%d", visits[curX][curY]);
    API_setText(curX, curY, buf);
}



static bool at_goal(void) {
    int w = API_mazeWidth();
    int h = API_mazeHeight();

    int cx1 = (w - 1) / 2;
    int cx2 = w / 2;
    int cy1 = (h - 1) / 2;
    int cy2 = h / 2;

    return (curX == cx1 || curX == cx2) &&
           (curY == cy1 || curY == cy2);
}



static void tremaux_step(void) {
    bool wallF = API_wallFront();
    bool wallL = API_wallLeft();
    bool wallR = API_wallRight();

    typedef struct {
        bool      available;
        Direction abs_dir;
        int       nextX, nextY;
        int       visitsCount;
        int       preference;   
    } Option;

    Option opts[4];

    #define SET_OPT(index, hasWall, relDir, prefVal)                 \
        do {                                                         \
            opts[index].available  = !(hasWall);                     \
            opts[index].preference = (prefVal);                      \
            if (opts[index].available) {                             \
                Direction d = (relDir);                              \
                opts[index].abs_dir = d;                             \
                int dx = 0, dy = 0;                                  \
                dir_to_delta(d, &dx, &dy);                           \
                int nx = curX + dx;                                  \
                int ny = curY + dy;                                  \
                opts[index].nextX = nx;                              \
                opts[index].nextY = ny;                              \
                if (nx < 0 || nx >= MAX_SIZE ||                      \
                    ny < 0 || ny >= MAX_SIZE) {                      \
                    opts[index].available  = false;                  \
                    opts[index].visitsCount = 9999;                  \
                } else {                                             \
                    opts[index].visitsCount = visits[nx][ny];        \
                }                                                    \
            }                                                        \
        } while (0)


    SET_OPT(0, wallF, dir,              0);
    SET_OPT(1, wallL, rotate_left(dir), 1);
    SET_OPT(2, wallR, rotate_right(dir),2);

    #undef SET_OPT


    if (prevX >= 0 && prevY >= 0) {
        opts[3].available   = true;
        opts[3].abs_dir     = rotate_back(dir);
        opts[3].nextX       = prevX;
        opts[3].nextY       = prevY;
        opts[3].visitsCount = visits[prevX][prevY];
        opts[3].preference  = 3;
    } else {
        opts[3].available = false;
    }

    int bestIdx   = -1;
    int bestScore = 999999;

    for (int i = 0; i < 4; i++) {
        if (!opts[i].available)
            continue;

        int v = opts[i].visitsCount;
        int score;

        if (v == 0)      score = 0;
        else if (v == 1) score = 10;
        else             score = 100;

        score = score * 10 + opts[i].preference;

        if (score < bestScore) {
            bestScore = score;
            bestIdx   = i;
        }
    }

    if (bestIdx == -1) {
        do_turn_back();
        return;
    }

    Direction target = opts[bestIdx].abs_dir;

    if (target == rotate_left(dir))
        do_turn_left();
    else if (target == rotate_right(dir))
        do_turn_right();
    else if (target == rotate_back(dir))
        do_turn_back();

    do_step_forward();
    enter_cell();
}



int main(void) {
    for (int x = 0; x < MAX_SIZE; x++)
        for (int y = 0; y < MAX_SIZE; y++)
            visits[x][y] = 0;

    API_clearAllColor();
    API_clearAllText();

    curX = 0;
    curY = 0;
    prevX = -1;
    prevY = -1;
    dir  = NORTH;

    if (API_wasReset())
        API_ackReset();

    enter_cell();

    while (1) {
        if (at_goal()) {
            API_setColor(curX, curY, 'b');
            API_setText(curX, curY, "G");
            break;
        }
        tremaux_step();
    }

    return 0;
}
