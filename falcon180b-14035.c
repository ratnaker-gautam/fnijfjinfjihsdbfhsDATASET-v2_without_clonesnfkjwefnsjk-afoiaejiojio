//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int maze[ROWS][COLS];

void init_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 0;
        }
    }
}

void generate_maze() {
    int i, j, k, l;
    int count = 0;
    int x = rand() % ROWS;
    int y = rand() % COLS;

    maze[x][y] = 1;
    count++;

    while (count < (ROWS * COLS) / 2) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        int nx = x + dx;
        int ny = y + dy;

        if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && maze[nx][ny] == 0) {
            maze[nx][ny] = 1;
            count++;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    generate_maze();
    print_maze();

    return 0;
}