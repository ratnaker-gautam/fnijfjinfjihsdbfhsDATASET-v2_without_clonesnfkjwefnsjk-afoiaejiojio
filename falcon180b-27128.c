//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: recursive
#include<stdio.h>
#include<stdlib.h>

//function to check if a number is valid in a row
int validRow(int board[9][9], int row, int num, int col){
    for(int i=0;i<9;i++){
        if(board[row][i]==num)
            return 0;
    }
    return 1;
}

//function to check if a number is valid in a column
int validCol(int board[9][9], int row, int num, int col){
    for(int i=0;i<9;i++){
        if(board[i][col]==num)
            return 0;
    }
    return 1;
}

//function to check if a number is valid in a 3x3 box
int validBox(int board[9][9], int row, int num, int col){
    int boxRow = row - row%3;
    int boxCol = col - col%3;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[boxRow+i][boxCol+j]==num)
                return 0;
        }
    }
    return 1;
}

//function to check if a number is valid in the Sudoku board
int validSudoku(int board[9][9], int row, int num, int col){
    return validRow(board,row,num,col) && validCol(board,row,num,col) && validBox(board,row,num,col);
}

//function to recursively fill the Sudoku board
void fillSudoku(int board[9][9], int row, int col){
    if(row==9){
        for(int i=0;i<9;i++){
            for(int j=0;j<9;j++){
                printf("%d ",board[i][j]);
            }
            printf("\n");
        }
        return;
    }
    if(col==9){
        fillSudoku(board,row+1,0);
        return;
    }
    if(board[row][col]!=0){
        fillSudoku(board,row,col+1);
        return;
    }
    for(int num=1;num<=9;num++){
        if(validSudoku(board,row,num,col)){
            board[row][col] = num;
            fillSudoku(board,row,col+1);
        }
    }
}

//main function
int main(){
    int board[9][9];
    int row,col;

    //initialize the board with zeros
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            board[i][j] = 0;
        }
    }

    //fill the board with valid numbers
    fillSudoku(board,0,0);

    return 0;
}