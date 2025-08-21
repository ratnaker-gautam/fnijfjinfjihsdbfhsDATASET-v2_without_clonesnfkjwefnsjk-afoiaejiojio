//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DENSITY 0.5
#define POROSITY 0.1
#define TOTAL_STEPS 1000
#define TOTAL_DROPS 500

int main() {
    int i, j, k, count = 0;
    int grid[ROWS][COLS] = {0};
    int drops[TOTAL_DROPS][2] = {0};
    int steps = 0;
    srand(time(NULL));
    for (i = 0; i < TOTAL_DROPS; i++) {
        drops[i][0] = rand() % ROWS;
        drops[i][1] = rand() % COLS;
    }

    while (steps < TOTAL_STEPS) {
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j] == 0) {
                    if (count < TOTAL_DROPS) {
                        if ((i == drops[count][0]) && (j == drops[count][1])) {
                            grid[i][j] = 1;
                            count++;
                        }
                    } else {
                        if (grid[i-1][j] == 1) {
                            grid[i][j] = 1;
                        } else if (grid[i][j+1] == 1) {
                            grid[i][j] = 1;
                        } else if (grid[i+1][j] == 1) {
                            grid[i][j] = 1;
                        } else if (grid[i][j-1] == 1) {
                            grid[i][j] = 1;
                        }
                    }
                }
            }
        }
        printf("\n");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j] == 1) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        steps++;
    }

    return 0;
}