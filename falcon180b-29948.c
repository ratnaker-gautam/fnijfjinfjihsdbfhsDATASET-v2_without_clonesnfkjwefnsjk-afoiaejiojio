//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: immersive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 9

//Function to check if a number is valid or not
int isValid(int board[SIZE][SIZE], int row, int col, int num)
{
    int i, j;
    for(i=0;i<SIZE;i++)
    {
        if(board[row][i] == num)
            return 0;
    }
    for(i=0;i<SIZE;i++)
    {
        if(board[i][col] == num)
            return 0;
    }
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for(i=boxRow;i<boxRow+3;i++)
    {
        for(j=boxCol;j<boxCol+3;j++)
        {
            if(board[i][j] == num)
                return 0;
        }
    }
    return 1;
}

//Function to solve Sudoku
void solveSudoku(int board[SIZE][SIZE])
{
    int i, j, count = 0;
    while(count < 81)
    {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        if(board[row][col] == 0)
        {
            int num = 1;
            while(num <= 9 &&!isValid(board, row, col, num))
            {
                num++;
            }
            board[row][col] = num;
            count++;
        }
    }
}

//Function to print Sudoku
void printSudoku(int board[SIZE][SIZE])
{
    int i, j;
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

//Main function
int main()
{
    srand(time(NULL));
    int board[SIZE][SIZE];
    int i, j;
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            board[i][j] = 0;
        }
    }
    solveSudoku(board);
    printf("Sudoku:\n");
    printSudoku(board);
    return 0;
}