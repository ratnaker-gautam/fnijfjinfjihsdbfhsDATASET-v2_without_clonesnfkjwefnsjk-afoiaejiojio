//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: Ken Thompson
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define N 9
void printSudoku(int grid[N][N]){
    int i, j;
    for(i=0;i<N;i++){
        for(j=0;j<N;j++){
            printf("%d%c", grid[i][j], j==N-1 ? '\n' : ' ');
        }
    }
}
bool isValid(int grid[N][N], int row, int col, int num){
    for(int i=0;i<N;i++){
        if(grid[row][i]==num || grid[i][col]==num)
            return false;
    }

    int boxRow = row - row % 3, boxCol = col - col % 3;
    for(int i=boxRow;i<boxRow+3;i++)
        for(int j=boxCol;j<boxCol+3;j++)
            if(grid[i][j]==num)
                return false;

    return true;
}
bool solveSudoku(int grid[N][N], int row, int col){
    if(row==N)
        return true;

    if(col==N)
        return solveSudoku(grid, row+1, 0);

    if(grid[row][col]!=0)
        return solveSudoku(grid, row, col+1);

    for(int num=1;num<=N;num++){
        if(isValid(grid, row, col, num)){
            grid[row][col] = num;
            if(solveSudoku(grid, row, col+1))
                return true;
            grid[row][col] = 0;
        }
    }

    return false;
}
int main(void){
    int grid[N][N], i, j;
    for(i=0;i<N;i++)
        for(j=0;j<N;j++)
            grid[i][j] = i*N + j + 1;

    printSudoku(grid);

    if(solveSudoku(grid, 0, 0)){
        printf("\nSolved Sudoku:\n");
        printSudoku(grid);
    }else{
        printf("\nFailed to solve Sudoku!\n");
    }

    return 0;
}