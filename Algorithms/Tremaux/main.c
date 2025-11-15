#include <stdio.h>
#include "tremaux.h"

// Helper to print maze
void print_maze(char maze[MAX_ROWS][MAX_COLS], int rows, int cols, Cell robot) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (r == robot.row && c == robot.col)
                printf("R");
            else
                printf("%c", maze[r][c]);
        }
        printf("\n");
    }
}

void run_test(const char *name, int rows, int cols, char maze[MAX_ROWS][MAX_COLS]) {
    printf("\n===== %s =====\n", name);

    Cell start = {0, 0};
    Cell goal  = {0, 0};


    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (maze[r][c] == 'S') start = (Cell){r, c};
            else if (maze[r][c] == 'G') goal = (Cell){r, c};

    Path p;
    int ok = solve_tremaux(maze, rows, cols, start, goal, &p);

    if (!ok) {
        printf("❌ No path found.\n");
        return;
    }

    printf("✔ Path found! Length = %d\n", p.length);
    for (int i = 0; i < p.length; i++)
        printf("(%d,%d)%s", p.cells[i].row, p.cells[i].col,
               (i == p.length - 1) ? "\n" : " -> ");
}

int main() {
    // Test 1
    char maze1[MAX_ROWS][MAX_COLS] = {
        "S....G"
    };

    // Test 2
    char maze2[MAX_ROWS][MAX_COLS] = {
        "S.#.G",
        "..#..",
        "..#.."
    };

    // Test 3
    char maze3[MAX_ROWS][MAX_COLS] = {
        "S....",
        ".##..",
        ".#G..",
        ".##..",
        "....."
    };

    // Test 4
    char maze4[MAX_ROWS][MAX_COLS] = {
        "S..#G",
        ".#.#.",
        ".#...",
        ".###.",
        "....."
    };

    // Test 5
    char maze5[MAX_ROWS][MAX_COLS] = {
        "S#...G",
        ".#.#..",
        ".#.#..",
        ".#....",
        "......"
    };

    run_test("Test 1: Straight Line",       1, 6, maze1);
    run_test("Test 2: Dead-end Case",       3, 5, maze2);
    run_test("Test 3: Loop Maze",           5, 5, maze3);
    run_test("Test 4: Multi-Junction",      5, 5, maze4);
    run_test("Test 5: Non-shortest Path",   5, 6, maze5);

    return 0;
}
