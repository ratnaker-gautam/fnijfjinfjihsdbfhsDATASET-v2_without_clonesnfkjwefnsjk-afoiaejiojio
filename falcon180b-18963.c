//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: accurate
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define ROWS 21
#define COLS 41

int maze[ROWS][COLS];

void init_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }
}

void print_maze() {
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

void generate_maze() {
    int i, j, k, l;
    int count = 0;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1) {
                maze[i][j] = 1;
            }
        }
    }
    while (count < ROWS * COLS - 10) {
        i = rand() % ROWS;
        j = rand() % COLS;
        if (maze[i][j] == 1) {
            k = rand() % 3 - 1 + i;
            l = rand() % 3 - 1 + j;
            if ((k >= 0 && k < ROWS && maze[k][j] == 1) ||
                (l >= 0 && l < COLS && maze[i][l] == 1)) {
                maze[i][j] = 0;
                count++;
            }
        }
    }
}

int main() {
    init_maze();
    generate_maze();
    print_maze();
    return 0;
}