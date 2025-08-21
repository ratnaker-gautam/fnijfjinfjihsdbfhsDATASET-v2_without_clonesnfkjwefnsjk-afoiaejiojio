//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: innovative
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#define SIZE 9
#define TRUE 1
#define FALSE 0

typedef struct{
    int row;
    int col;
}cell;

typedef struct{
    int val;
    int row;
    int col;
}num;

void printSudoku(int sudoku[SIZE][SIZE]){
    int i,j;
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
            printf("%d ",sudoku[i][j]);
        }
        printf("\n");
    }
}

int isValid(int sudoku[SIZE][SIZE],int row,int col,int num){
    int i,j;
    for(i=0;i<SIZE;i++){
        if(sudoku[row][i]==num) return FALSE;
    }
    for(i=0;i<SIZE;i++){
        if(sudoku[i][col]==num) return FALSE;
    }
    int subRow=(row/3)*3;
    int subCol=(col/3)*3;
    for(i=subRow;i<subRow+3;i++){
        for(j=subCol;j<subCol+3;j++){
            if(sudoku[i][j]==num) return FALSE;
        }
    }
    return TRUE;
}

int solveSudoku(int sudoku[SIZE][SIZE]){
    int i,j,row,col,k;
    int count=0;
    while(count<81){
        row=rand()%SIZE;
        col=rand()%SIZE;
        if(sudoku[row][col]==0){
            for(k=1;k<=SIZE;k++){
                if(isValid(sudoku,row,col,k)){
                    sudoku[row][col]=k;
                    count++;
                    break;
                }
            }
        }
    }
    return 1;
}

int main(){
    int sudoku[SIZE][SIZE];
    int i,j;
    srand(time(NULL));
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
            sudoku[i][j]=0;
        }
    }
    solveSudoku(sudoku);
    printf("Sudoku:\n");
    printSudoku(sudoku);
    return 0;
}