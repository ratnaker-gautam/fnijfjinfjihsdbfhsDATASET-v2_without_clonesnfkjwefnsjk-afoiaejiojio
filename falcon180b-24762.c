//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define COLS 50
#define ROWS 30

char grid[ROWS][COLS];

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next() {
    int i, j, count;
    char newgrid[ROWS][COLS];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            if (i > 0 && grid[i - 1][j]) {
                count++;
            }
            if (i < ROWS - 1 && grid[i + 1][j]) {
                count++;
            }
            if (j > 0 && grid[i][j - 1]) {
                count++;
            }
            if (j < COLS - 1 && grid[i][j + 1]) {
                count++;
            }

            if (grid[i][j] && count == 2 || count == 3) {
                newgrid[i][j] = 1;
            } else if (grid[i][j] && count!= 2 && count!= 3) {
                newgrid[i][j] = 0;
            } else if (count == 3) {
                newgrid[i][j] = 1;
            } else {
                newgrid[i][j] = 0;
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = newgrid[i][j];
        }
    }
}

int main() {
    init();
    while (1) {
        draw();
        next();
        usleep(100000);
    }

    return 0;
}