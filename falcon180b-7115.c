//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // Initialize the maze with walls and open spaces
                        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
                        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
                        {0, 1, 1, 0, 0, 0, 0, 0, 1, 0},
                        {0, 1, 1, 1, 0, 0, 0, 0, 1, 0},
                        {0, 1, 1, 1, 1, 0, 0, 0, 1, 0},
                        {0, 1, 1, 1, 1, 1, 0, 0, 1, 0},
                        {0, 1, 1, 1, 1, 1, 1, 0, 1, 0},
                        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

void drawMaze(int maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("# ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generateMaze(int maze[ROWS][COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == 0 || j == 0 || i == ROWS - 1 || j == COLS - 1) {
                maze[i][j] = 1;
            } else {
                maze[i][j] = rand() % 2;
            }
        }
    }
}

int main(void) {
    int maze[ROWS][COLS];
    generateMaze(maze);
    drawMaze(maze);
    return 0;
}