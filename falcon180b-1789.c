//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define SIZE 100

int grid[ROWS][COLS];
int start_row, start_col;
int end_row, end_col;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void generate_path() {
    srand(time(NULL));
    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    end_row = rand() % ROWS;
    end_col = rand() % COLS;

    grid[start_row][start_col] = 1;
    grid[end_row][end_col] = 2;
}

int can_move(int row, int col, int dir) {
    int new_row = row + dir;
    int new_col = col + dir;

    if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && grid[new_row][new_col] == 0) {
        return 1;
    } else {
        return 0;
    }
}

void move(int row, int col, int dir) {
    int new_row = row + dir;
    int new_col = col + dir;

    if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && grid[new_row][new_col] == 0) {
        grid[row][col] = 0;
        grid[new_row][new_col] = 1;
        row = new_row;
        col = new_col;
    }
}

int main() {
    init_grid();
    generate_path();

    int row = start_row;
    int col = start_col;

    while (row!= end_row || col!= end_col) {
        print_grid();
        int dir = rand() % 4;

        if (can_move(row, col, dir)) {
            move(row, col, dir);
        }
    }

    printf("Reached destination!\n");

    return 0;
}