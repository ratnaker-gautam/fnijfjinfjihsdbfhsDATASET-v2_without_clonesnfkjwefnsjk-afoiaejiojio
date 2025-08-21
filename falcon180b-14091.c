//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9
#define BOX_SIZE 3
#define BOXES (ROWS / BOX_SIZE)
#define MAX_NUM 9
#define MAX_ATTEMPTS 1000
#define MAX_BACKTRACKS 1000

int grid[ROWS][COLS] = {0};
int solution[ROWS][COLS] = {0};

int is_valid(int row, int col, int num) {
    for (int i = 0; i < ROWS; i++) {
        if (solution[i][col] == num)
            return 0;
    }
    for (int i = 0; i < COLS; i++) {
        if (solution[row][i] == num)
            return 0;
    }
    int box_row = row - row % BOX_SIZE;
    int box_col = col - col % BOX_SIZE;
    for (int i = box_row; i < box_row + BOX_SIZE; i++) {
        for (int j = box_col; j < box_col + BOX_SIZE; j++) {
            if (solution[i][j] == num)
                return 0;
        }
    }
    return 1;
}

void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % MAX_NUM + 1;
        }
    }
    printf("Original Grid:\n");
    print_grid(grid);
    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (grid[row][col] == 0) {
            for (int num = 1; num <= MAX_NUM; num++) {
                if (is_valid(row, col, num)) {
                    grid[row][col] = num;
                    break;
                }
            }
        }
        attempts++;
    }
    printf("\nSolved Grid:\n");
    print_grid(grid);
    return 0;
}