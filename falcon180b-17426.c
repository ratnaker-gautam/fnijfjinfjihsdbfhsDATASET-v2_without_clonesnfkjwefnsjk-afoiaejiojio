//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];
int solution[ROWS][COLS];
int start_row, start_col, end_row, end_col;

void generate_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    end_row = rand() % ROWS;
    end_col = rand() % COLS;
    while (maze[start_row][start_col] || maze[end_row][end_col]) {
        start_row = rand() % ROWS;
        start_col = rand() % COLS;
        end_row = rand() % ROWS;
        end_col = rand() % COLS;
    }
    maze[start_row][start_col] = 0;
    maze[end_row][end_col] = 0;
}

void print_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j]) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void solve_maze(int row, int col) {
    int i, j, k;
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if (maze[row][col]) {
        return;
    }
    if (row == end_row && col == end_col) {
        solution[row][col] = 1;
        return;
    }
    if (solution[row][col]) {
        return;
    }
    solution[row][col] = 1;
    for (k = 0; k < 4; k++) {
        if (k == 0 && col > 0 &&!maze[row][col - 1]) {
            solve_maze(row, col - 1);
        } else if (k == 1 && col < COLS - 1 &&!maze[row][col + 1]) {
            solve_maze(row, col + 1);
        } else if (k == 2 && row > 0 &&!maze[row - 1][col]) {
            solve_maze(row - 1, col);
        } else if (k == 3 && row < ROWS - 1 &&!maze[row + 1][col]) {
            solve_maze(row + 1, col);
        }
    }
    solution[row][col] = 0;
}

int main() {
    srand(time(0));
    generate_maze();
    print_maze();
    solve_maze(start_row, start_col);
    print_maze();
    return 0;
}