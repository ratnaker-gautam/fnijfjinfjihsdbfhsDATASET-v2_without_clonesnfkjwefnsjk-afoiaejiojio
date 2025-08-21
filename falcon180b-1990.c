//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_TRIES 1000

int grid[MAX_SIZE][MAX_SIZE] = {0};
int solution[MAX_SIZE][MAX_SIZE] = {0};

void print_grid(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int grid[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        if (grid[row][i] == num)
            return 0;
    }

    for (i = 0; i < MAX_SIZE; i++) {
        if (grid[i][col] == num)
            return 0;
    }

    for (i = row - row % 3; i < row; i++) {
        for (j = col - col % 3; j < col; j++) {
            if (grid[i][j] == num)
                return 0;
        }
    }

    return 1;
}

void backtrack(int grid[MAX_SIZE][MAX_SIZE], int solution[MAX_SIZE][MAX_SIZE], int row, int col) {
    if (col == MAX_SIZE) {
        col = 0;
        row++;
    }

    if (row == MAX_SIZE) {
        printf("Solution: \n");
        print_grid(solution);
        exit(0);
    }

    int num = 1;

    while (num <= MAX_SIZE) {
        if (is_valid(grid, row, col, num)) {
            solution[row][col] = num;
            grid[row][col] = num;
            backtrack(grid, solution, row, col + 1);
        }
        num++;
    }
}

int main() {
    int i, j;
    int grid[MAX_SIZE][MAX_SIZE] = {0};
    int solution[MAX_SIZE][MAX_SIZE] = {0};

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = rand() % MAX_SIZE + 1;
        }
    }

    backtrack(grid, solution, 0, 0);

    return 0;
}