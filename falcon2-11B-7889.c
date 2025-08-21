//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WALL '#'
#define PATH '.'

#define ROWS 20
#define COLS 20

int main() {
    char maze[ROWS][COLS];
    int row, col, x, y, dx, dy, i, j;

    // Initialize the maze
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            maze[row][col] = PATH;
        }
    }

    // Create the maze using a random walk algorithm
    srand(time(NULL)); // Seed the random number generator

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            x = (rand() % ROWS);
            y = (rand() % COLS);
            dx = (rand() % 2)? 1 : -1;
            dy = (rand() % 2)? 1 : -1;

            for (;;) {
                maze[x][y] = WALL;

                x += dx;
                y += dy;

                if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
                    break;
                }

                if (maze[x][y] == WALL) {
                    maze[x][y] = PATH;
                    break;
                }
            }
        }
    }

    // Print the maze to the console
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            printf("%c", maze[row][col]);
        }
        printf("\n");
    }

    return 0;
}