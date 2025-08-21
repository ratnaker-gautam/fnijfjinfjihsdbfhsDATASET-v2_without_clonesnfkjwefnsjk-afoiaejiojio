//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 9

//Function to check if a number is valid in a given row, column or box
int isValid(int board[N][N], int row, int col, int num)
{
    int i, j;
    for(i=0; i<N; i++)
    {
        if(board[row][i] == num || board[i][col] == num)
        {
            return 0;
        }
    }
    int boxRow = (row/3)*3;
    int boxCol = (col/3)*3;
    for(i=boxRow; i<boxRow+3; i++)
    {
        for(j=boxCol; j<boxCol+3; j++)
        {
            if(board[i][j] == num)
            {
                return 0;
            }
        }
    }
    return 1;
}

//Function to solve the Sudoku puzzle
void solveSudoku(int board[N][N])
{
    int i, j;
    for(i=0; i<N; i++)
    {
        for(j=0; j<N; j++)
        {
            if(board[i][j] == 0)
            {
                int num = 1;
                while(!isValid(board, i, j, num))
                {
                    num++;
                }
                board[i][j] = num;
            }
        }
    }
}

//Function to print the Sudoku puzzle
void printSudoku(int board[N][N])
{
    int i, j;
    for(i=0; i<N; i++)
    {
        for(j=0; j<N; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

//Function to generate a random Sudoku puzzle
void generateSudoku(int board[N][N])
{
    int i, j;
    srand(time(NULL));
    for(i=0; i<N; i++)
    {
        for(j=0; j<N; j++)
        {
            board[i][j] = rand()%N+1;
        }
    }
}

int main()
{
    int board[N][N];
    generateSudoku(board);
    printf("Original Sudoku Puzzle:\n");
    printSudoku(board);
    solveSudoku(board);
    printf("\n\nSolved Sudoku Puzzle:\n");
    printSudoku(board);
    return 0;
}