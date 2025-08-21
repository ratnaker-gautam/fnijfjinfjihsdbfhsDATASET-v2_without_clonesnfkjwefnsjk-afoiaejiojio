//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];
int current_x = 0;
int current_y = 0;
int next_x;
int next_y;

void make_path(int x, int y, int rows, int cols) {
    if (x < 0 || y < 0 || x >= rows || y >= cols) {
        return;
    }
    if (maze[x][y] == 1) {
        return;
    }
    maze[x][y] = 1;
    if (x == rows - 1 && y == cols - 1) {
        return;
    }
    next_x = (x + 1) % rows;
    next_y = (y + 1) % cols;
    make_path(next_x, next_y, rows, cols);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = 0;
        }
    }
    current_x = 0;
    current_y = 0;
    make_path(current_x, current_y, ROWS, COLS);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}