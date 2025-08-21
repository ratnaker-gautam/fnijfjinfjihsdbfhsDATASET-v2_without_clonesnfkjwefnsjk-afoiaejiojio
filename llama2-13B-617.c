//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100

typedef struct {
    int x, y;
} cell;

cell grid[N][N];

void init_grid(void) {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j].x = i * 10 + j;
            grid[i][j].y = i * 10 + j;
        }
    }
}

void update_grid(void) {
    int i, j, k, l;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            k = grid[i][j].x;
            l = grid[i][j].y;

            if (k == 0 || l == 0) {
                continue;
            }

            if (k < l) {
                grid[i][j].x = k - 1;
                grid[i][j].y = l - 1;
            } else if (k > l) {
                grid[i][j].x = k + 1;
                grid[i][j].y = l + 1;
            } else {
                grid[i][j].x = k;
                grid[i][j].y = l;
            }
        }
    }
}

void print_grid(void) {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j].x);
        }
        printf("\n");
    }
}

int main(void) {
    init_grid();

    for (int i = 0; i < 100; i++) {
        update_grid();
        print_grid();
    }

    return 0;
}