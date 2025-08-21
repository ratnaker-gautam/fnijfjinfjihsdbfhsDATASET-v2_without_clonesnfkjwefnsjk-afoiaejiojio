//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define W 80
#define H 24
#define REPEAT 100000

int main() {
    int grid[H][W];
    int next[H][W];
    int i, j, k, l, gen;
    char *g = malloc((H + 1) * W + 1);

    for (i = 0; i < H; ++i) {
        for (j = 0; j < W; ++j) {
            grid[i][j] = 0;
        }
    }

    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;
    grid[2][3] = 1;
    grid[1][3] = 1;

    for (gen = 0; gen < REPEAT; gen++) {
        for (i = 0; i < H; ++i) {
            for (j = 0; j < W; ++j) {
                int cnt = 0;
                int x = i;
                int y = j;
                if (x == 0) x = H - 1; else if (x == H - 1) x = 0;
                if (y == 0) y = W - 1; else if (y == W - 1) y = 0;
                for (k = x - 1; k <= x + 1; k++) {
                    for (l = y - 1; l <= y + 1; l++) {
                        cnt += grid[k][l];
                    }
                }
                cnt -= grid[i][j];
                if (grid[i][j]) {
                    next[i][j] = cnt == 2 || cnt == 3;
                } else {
                    next[i][j] = cnt == 3;
                }
            }
        }
        memcpy(grid, next, sizeof(grid));
        for (i = 0; i < H; ++i) {
            for (j = 0; j < W; ++j) {
                g[(i * W) + j] = grid[i][j] ? '#' : ' ';
            }
            g[(i * W) + W] = '\n';
        }
        g[H * W] = '\0';
        printf(g);
    }

    free(g);
    return 0;
}