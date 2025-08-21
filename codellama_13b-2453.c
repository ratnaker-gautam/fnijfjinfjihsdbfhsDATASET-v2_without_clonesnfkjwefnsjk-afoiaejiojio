//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j] ? 'X' : ' ');
        }
        printf("\n");
    }
}

int main() {
    int grid[ROWS][COLS];
    int neighbors;

    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    while (1) {
        print_grid(grid);

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                neighbors = 0;

                if (i > 0 && j > 0 && grid[i - 1][j - 1]) neighbors++;
                if (i > 0 && grid[i - 1][j]) neighbors++;
                if (i > 0 && j < COLS - 1 && grid[i - 1][j + 1]) neighbors++;
                if (j > 0 && grid[i][j - 1]) neighbors++;
                if (j < COLS - 1 && grid[i][j + 1]) neighbors++;
                if (i < ROWS - 1 && j > 0 && grid[i + 1][j - 1]) neighbors++;
                if (i < ROWS - 1 && grid[i + 1][j]) neighbors++;
                if (i < ROWS - 1 && j < COLS - 1 && grid[i + 1][j + 1]) neighbors++;

                if (grid[i][j]) {
                    if (neighbors < 2 || neighbors > 3) grid[i][j] = 0;
                } else {
                    if (neighbors == 3) grid[i][j] = 1;
                }
            }
        }

        sleep(1);
    }

    return 0;
}