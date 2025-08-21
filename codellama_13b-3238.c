//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
/* Game of Life example program in a Claude Shannon style */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 32 /* grid size */
#define M 32 /* grid size */

int grid[N][M]; /* game grid */
int next_grid[N][M]; /* next game grid */

int alive(int x, int y) { /* is the cell at (x, y) alive? */
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i != 0 || j != 0) { /* skip the cell itself */
                count += grid[x+i][y+j];
            }
        }
    }
    return count == 3 || (count == 2 && grid[x][y] == 1);
}

void print_grid() { /* print the current game grid */
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); /* initialize random seed */

    /* initialize the game grid */
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    /* run the game */
    for (int i = 0; i < 100; i++) {
        /* calculate the next state of the game */
        for (int x = 0; x < N; x++) {
            for (int y = 0; y < M; y++) {
                next_grid[x][y] = alive(x, y);
            }
        }

        /* swap the current and next grids */
        for (int x = 0; x < N; x++) {
            for (int y = 0; y < M; y++) {
                grid[x][y] = next_grid[x][y];
            }
        }

        /* print the current state of the game */
        print_grid();
        printf("\n");
    }

    return 0;
}