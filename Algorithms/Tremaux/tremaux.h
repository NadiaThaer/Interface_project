#ifndef TREMAUX_H
#define TREMAUX_H

#define MAX_ROWS 16
#define MAX_COLS 16
#define MAX_PATH (MAX_ROWS * MAX_COLS)

static const int DR[4] = { -1, 0, 1, 0 };
static const int DC[4] = { 0, 1, 0, -1 };

typedef struct {
    int row, col;
} Cell;

typedef struct {
    Cell cells[MAX_PATH];
    int length;
} Path;


int solve_tremaux(
    char maze[MAX_ROWS][MAX_COLS],
    int rows,
    int cols,
    Cell start,
    Cell goal,
    Path *out_path
);

#endif
