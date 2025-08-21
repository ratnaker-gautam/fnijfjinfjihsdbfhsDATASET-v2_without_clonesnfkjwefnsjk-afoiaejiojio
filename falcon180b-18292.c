//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int randNum(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void printSudoku(int sudoku[9][9]) {
    for(int i=0; i<9; i++) {
        for(int j=0; j<9; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

void generateSudoku(int sudoku[9][9]) {
    for(int i=0; i<9; i++) {
        for(int j=0; j<9; j++) {
            sudoku[i][j] = randNum(1, 9);
        }
    }
}

void solveSudoku(int sudoku[9][9]) {
    int row, col;
    for(row=0; row<9; row++) {
        for(col=0; col<9; col++) {
            if(sudoku[row][col] == 0) {
                int num = randNum(1, 9);
                while(!isValid(sudoku, row, col, num)) {
                    num = randNum(1, 9);
                }
                sudoku[row][col] = num;
            }
        }
    }
}

int isValid(int sudoku[9][9], int row, int col, int num) {
    for(int i=0; i<9; i++) {
        if(sudoku[row][i] == num || sudoku[i][col] == num) {
            return 0;
        }
    }
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for(int i=boxRow; i<boxRow+3; i++) {
        for(int j=boxCol; j<boxCol+3; j++) {
            if(sudoku[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int sudoku[9][9];
    generateSudoku(sudoku);
    printf("Before solving:\n");
    printSudoku(sudoku);
    solveSudoku(sudoku);
    printf("\nAfter solving:\n");
    printSudoku(sudoku);
    return 0;
}