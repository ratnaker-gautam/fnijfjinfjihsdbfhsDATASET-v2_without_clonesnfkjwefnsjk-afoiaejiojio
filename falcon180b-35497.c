//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: accurate
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int sudoku[9][9] = { {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0} };

int rows[9];
int cols[9];
int box[3][3];

int isValid(int x, int y, int num) {
    int i, j;
    for(i=0; i<9; i++) {
        if(rows[i] == num || cols[i] == num || box[i/3][i%3] == num) {
            return 0;
        }
    }
    int boxRow = y/3*3;
    int boxCol = x/3*3;
    for(i=boxRow; i<boxRow+3; i++) {
        for(j=boxCol; j<boxCol+3; j++) {
            if(sudoku[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void printSudoku() {
    int i, j;
    for(i=0; i<9; i++) {
        for(j=0; j<9; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int x, y;
    for(x=0; x<9; x++) {
        for(y=0; y<9; y++) {
            if(sudoku[x][y] == 0) {
                int num = 1;
                while(num <= 9) {
                    if(isValid(x, y, num)) {
                        sudoku[x][y] = num;
                        rows[x] = num;
                        cols[y] = num;
                        box[x/3][y/3] = num;
                        break;
                    }
                    num++;
                }
            }
        }
    }
    printSudoku();
    return 0;
}