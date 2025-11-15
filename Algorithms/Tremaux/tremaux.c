#include "tremaux.h"
#include <string.h>
#include <stdio.h>

static int edge_mark[MAX_ROWS][MAX_COLS][4];

static int opposite(int d) {
    return (d + 2) % 4;
}

// التحقق إذا الخلية صالحة للمشي
static int is_free(char maze[MAX_ROWS][MAX_COLS], int rows, int cols, int r, int c) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return 0;
    char ch = maze[r][c];
    return (ch == '.' || ch == 'S' || ch == 'G');
}

int solve_tremaux(
    char maze[MAX_ROWS][MAX_COLS],
    int rows,
    int cols,
    Cell start,
    Cell goal,
    Path *out_path
) {
    memset(edge_mark, 0, sizeof(edge_mark));
    out_path->length = 0;

    Cell cur = start;
    int prev_dir = -1;

    while (1) {
        out_path->cells[out_path->length++] = cur;

        if (cur.row == goal.row && cur.col == goal.col) {
            return 1;
        }

        int unv[4], unv_count = 0;
        int once[4], once_count = 0;

        for (int d = 0; d < 4; d++) {
            int nr = cur.row + DR[d];
            int nc = cur.col + DC[d];

            if (!is_free(maze, rows, cols, nr, nc)) continue;

            int mark = edge_mark[cur.row][cur.col][d];
            if (mark == 0) unv[unv_count++] = d;
            else if (mark == 1) once[once_count++] = d;
        }

        int chosen = -1;

        if (unv_count > 0) {
            chosen = unv[0];
        } else if (once_count > 0) {
            for (int i = 0; i < once_count; i++)
                if (once[i] != opposite(prev_dir))
                    chosen = once[i];
            if (chosen == -1)
                chosen = once[0];
        } else {
            chosen = opposite(prev_dir);
        }

        int nr = cur.row + DR[chosen];
        int nc = cur.col + DC[chosen];

        edge_mark[cur.row][cur.col][chosen]++;
        edge_mark[nr][nc][opposite(chosen)]++;

        prev_dir = chosen;
        cur.row = nr;
        cur.col = nc;

        if (out_path->length >= MAX_PATH - 1)
            return 0;
    }
}
