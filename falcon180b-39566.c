//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 9
#define MAX_COLS 9
#define MAX_GRID_SIZE 81

int grid[MAX_ROWS][MAX_COLS];
int solution[MAX_ROWS][MAX_COLS];

void print_grid(int grid[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void print_solution(int solution[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }
}

int is_valid_row(int row, int num) {
    int i;
    for (i = 0; i < MAX_COLS; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

int is_valid_col(int col, int num) {
    int i;
    for (i = 0; i < MAX_ROWS; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

int is_valid_square(int row, int col, int num) {
    int i, j;
    for (i = row - row % 3; i < row + row % 3; i++) {
        for (j = col - col % 3; j < col + col % 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void backtrack(int row, int col) {
    if (row == MAX_ROWS - 1 && col == MAX_COLS - 1) {
        print_solution(solution);
        exit(0);
    } else if (col == MAX_COLS - 1) {
        row++;
        col = 0;
    } else {
        col++;
    }

    int num = 1;
    while (num <= MAX_GRID_SIZE) {
        if (is_valid_row(row, num) && is_valid_col(col, num) && is_valid_square(row, col, num)) {
            solution[row][col] = num;
            grid[row][col] = num;
            backtrack(row, col + 1);
        }
        num++;
    }

    grid[row][col] = 0;
}

int main() {
    srand(time(NULL));

    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            grid[i][j] = rand() % MAX_GRID_SIZE + 1;
        }
    }

    print_grid(grid);

    backtrack(0, 0);

    return 0;
}