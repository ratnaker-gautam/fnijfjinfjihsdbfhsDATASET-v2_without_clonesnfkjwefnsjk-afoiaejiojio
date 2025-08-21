//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];

void generateMaze() {
    int i, j, x, y;
    int count = 0;
    srand(time(NULL));

    // Initialize maze with walls
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }

    // Set start and end points
    maze[0][0] = 0;
    maze[ROWS-1][COLS-1] = 0;

    // Generate random paths
    while (count < ROWS*COLS/2) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (maze[x][y] == 1 && count < ROWS*COLS/2) {
            maze[x][y] = 0;
            count++;
        }
    }
}

void printMaze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    generateMaze();
    printMaze();
    return 0;
}