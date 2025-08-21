//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 10
#define COLS 10

int main() {
    int i, j, m, n;
    int walls[ROWS][COLS];
    int maze[ROWS][COLS];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            walls[i][j] = 0;
            maze[i][j] = 0;
        }
    }

    // Generate walls
    srand(time(NULL));
    for (i = 0; i < ROWS - 1; i++) {
        for (j = 0; j < COLS; j++) {
            if (rand() % 100 < 50) {
                walls[i][j] = 1;
            }
        }
    }

    // Generate maze
    for (m = 0; m < ROWS; m++) {
        for (n = 0; n < COLS; n++) {
            if (walls[m][n] == 0 && maze[m][n] == 0) {
                maze[m][n] = 1;
                for (i = 0; i < ROWS; i++) {
                    for (j = 0; j < COLS; j++) {
                        if (walls[i][j] == 0 && maze[i][j] == 0) {
                            walls[i][j] = 1;
                        }
                    }
                }
            }
        }
    }

    // Print maze
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}