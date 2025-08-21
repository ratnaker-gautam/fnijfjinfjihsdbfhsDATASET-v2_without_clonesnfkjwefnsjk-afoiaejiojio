//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void drawMaze(char maze[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int isValid(int x, int y, int rows, int cols) {
    if (x >= 0 && x < rows && y >= 0 && y < cols) {
        return 1;
    }
    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    int startX = rand() % ROWS;
    int startY = rand() % COLS;

    while (!isValid(startX, startY, ROWS, COLS)) {
        startX = rand() % ROWS;
        startY = rand() % COLS;
    }

    maze[startX][startY] = 2;
}

int main() {
    char maze[ROWS][COLS];

    generateMaze(maze);
    drawMaze(maze);

    return 0;
}