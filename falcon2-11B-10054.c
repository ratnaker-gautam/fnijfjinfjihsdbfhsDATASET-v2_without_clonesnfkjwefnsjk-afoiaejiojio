//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROW 9
#define MAX_COL 9

int isValid(int grid[MAX_ROW][MAX_COL], int row, int col, int num) {
    for(int i = 0; i < MAX_COL; i++) {
        if(grid[row][i] == num) return 0;
        if(grid[i][col] == num) return 0;
        if(grid[3*(row/3) + i/3][3*(col/3) + i%3] == num) return 0;
    }
    return 1;
}

int solveSudoku(int grid[MAX_ROW][MAX_COL]) {
    int row = 0;
    int col = 0;
    while(row < MAX_ROW && col < MAX_COL) {
        int num = 0;
        while(num == 0) {
            if(grid[row][col]!= 0) {
                num = grid[row][col];
            }
            else {
                num = 1;
                for(int i = 0; i < MAX_COL; i++) {
                    if(isValid(grid, row, i, num)) {
                        grid[row][i] = num;
                        if(solveSudoku(grid)) return 1;
                        grid[row][i] = 0;
                    }
                }
            }
        }
        row++;
        col = (col + 1) % MAX_COL;
    }
    return 0;
}

int main() {
    int grid[MAX_ROW][MAX_COL] = { 0 };
    solveSudoku(grid);
    for(int i = 0; i < MAX_ROW; i++) {
        for(int j = 0; j < MAX_COL; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    return 0;
}