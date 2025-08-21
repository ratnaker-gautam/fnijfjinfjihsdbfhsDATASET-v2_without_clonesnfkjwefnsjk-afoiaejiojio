//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: scalable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<stdbool.h>
#define N 9

//Function to check if a number can be placed in a given position
bool canPlace(int board[N][N], int row, int col, int num){
    int i, j;
    for(i=0; i<N; i++){
        if(board[row][i] == num)
            return false;
    }
    for(i=0; i<N; i++){
        if(board[i][col] == num)
            return false;
    }
    int startRow = (row/3)*3;
    int startCol = (col/3)*3;
    for(i=startRow; i<startRow+3; i++){
        for(j=startCol; j<startCol+3; j++){
            if(board[i][j] == num)
                return false;
        }
    }
    return true;
}

//Function to solve the Sudoku puzzle
bool solve(int board[N][N]){
    int row, col;
    for(row=0; row<N; row++){
        for(col=0; col<N; col++){
            if(board[row][col] == 0){
                for(int num=1; num<=9; num++){
                    if(canPlace(board, row, col, num)){
                        board[row][col] = num;
                        if(solve(board))
                            return true;
                        board[row][col] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

//Function to print the Sudoku puzzle
void printBoard(int board[N][N]){
    int i, j;
    for(i=0; i<N; i++){
        for(j=0; j<N; j++){
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

//Main function to run the program
int main(){
    int board[N][N];
    srand(time(NULL));
    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            board[i][j] = rand()%9+1;
        }
    }
    printBoard(board);
    if(solve(board)){
        printf("\nThe puzzle has been solved!\n");
        printBoard(board);
    }
    else{
        printf("\nThe puzzle cannot be solved!\n");
    }
    return 0;
}