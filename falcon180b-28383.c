//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

int maze[ROWS][COLS];
int solution[ROWS][COLS];
int start_row, start_col, end_row, end_col;

void init_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }
    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    end_row = rand() % ROWS;
    end_col = rand() % COLS;
    maze[start_row][start_col] = 0;
    maze[end_row][end_col] = 0;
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

void solve_maze() {
    int i, j;
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int next_row, next_col;
    int k;
    for (i = start_row; i!= end_row; i += dir[k][0]) {
        for (j = start_col; j!= end_col; j += dir[k][1]) {
            if (maze[i][j] == 1) {
                maze[i][j] = 0;
                solution[i][j] = 1;
                k = rand() % 4;
            }
        }
    }
}

void print_solution() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (solution[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    print_maze();
    solve_maze();
    print_solution();
    return 0;
}