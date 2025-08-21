//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

typedef struct {
    int row;
    int col;
} Coord;

int maze[ROWS][COLS];

void fillMaze(int rows, int cols) {
    srand(time(NULL));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = -1;
        }
    }

    int x = 0;
    int y = 0;

    while (x < rows && y < cols) {
        int r = rand() % rows;
        int c = rand() % cols;

        if (maze[r][c]!= -1) {
            x = r + 1;
            y = c + 1;
        } else {
            maze[r][c] = x;
            maze[x][y] = y;
            x++;
            y++;
        }
    }
}

int main() {
    fillMaze(ROWS, COLS);

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}