//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Linus Torvalds
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 9

int row[SIZE][SIZE], col[SIZE][SIZE], box[SIZE][SIZE];
int grid[SIZE][SIZE];

bool is_safe(int r, int c, int n) {
    return !(row[r][n] || col[c][n] || box[(r / 3) * 3 + c / 3][n]);
}

bool solve(int r, int c) {
    if (r == SIZE) {
        return true;
    }
    if (c == SIZE) {
        return solve(r + 1, 0);
    }
    if (grid[r][c] != 0) {
        return solve(r, c + 1);
    }
    for (int n = 1; n <= SIZE; n++) {
        if (is_safe(r, c, n)) {
            row[r][n] = col[c][n] = box[(r / 3) * 3 + c / 3][n] = true;
            grid[r][c] = n;
            if (solve(r, c + 1)) {
                return true;
            }
            row[r][n] = col[c][n] = box[(r / 3) * 3 + c / 3][n] = false;
            grid[r][c] = 0;
        }
    }
    return false;
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    memset(row, false, sizeof(row));
    memset(col, false, sizeof(col));
    memset(box, false, sizeof(box));
    memset(grid, 0, sizeof(grid));

    grid[0][0] = 5;
    grid[0][1] = 3;
    grid[0][4] = 6;
    grid[1][0] = 6;
    grid[1][3] = 1;
    grid[1][4] = 7;
    grid[2][1] = 1;
    grid[2][4] = 2;
    grid[2][8] = 8;
    grid[3][2] = 6;
    grid[3][7] = 1;
    grid[4][0] = 6;
    grid[4][6] = 2;
    grid[5][1] = 6;
    grid[5][7] = 3;
    grid[6][0] = 4;
    grid[6][3] = 6;
    grid[6][6] = 5;
    grid[7][0] = 7;
    grid[7][4] = 8;
    grid[7][5] = 9;
    grid[8][4] = 3;
    grid[8][8] = 1;

    if (solve(0, 0)) {
        print_grid();
    } else {
        printf("No solution exists");
    }

    return 0;
}