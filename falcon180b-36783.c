//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 9

void printBoard(int board[SIZE][SIZE])
{
    int i, j;
    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void initializeBoard(int board[SIZE][SIZE])
{
    int i, j;
    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            board[i][j] = 0;
        }
    }
}

int isValid(int board[SIZE][SIZE], int row, int col, int num)
{
    int i, j;
    for(i=0; i<SIZE; i++)
    {
        if(board[row][i] == num || board[i][col] == num)
        {
            return 0;
        }
    }
    int startRow = (row/3)*3;
    int startCol = (col/3)*3;
    for(i=startRow; i<startRow+3; i++)
    {
        for(j=startCol; j<startCol+3; j++)
        {
            if(board[i][j] == num)
            {
                return 0;
            }
        }
    }
    return 1;
}

void fillBoard(int board[SIZE][SIZE])
{
    int i, j;
    int num = 1;
    srand(time(0));
    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if(board[i][j] == 0)
            {
                if(isValid(board, i, j, num))
                {
                    board[i][j] = num;
                    num++;
                }
            }
        }
    }
}

int main()
{
    int board[SIZE][SIZE];
    initializeBoard(board);
    fillBoard(board);
    printBoard(board);
    return 0;
}