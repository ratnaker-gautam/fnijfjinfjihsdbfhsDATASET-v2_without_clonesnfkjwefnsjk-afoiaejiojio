//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: random
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void generateBoard(int board[9][9])
{
    int i,j;
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            board[i][j] = rand()%9+1;
        }
    }
}

int isValid(int board[9][9],int row,int col,int num)
{
    int i,j;
    for(i=0;i<9;i++)
    {
        if(board[row][i] == num || board[i][col] == num)
        {
            return 0;
        }
    }
    int boxRow = row/3*3;
    int boxCol = col/3*3;
    for(i=boxRow;i<boxRow+3;i++)
    {
        for(j=boxCol;j<boxCol+3;j++)
        {
            if(board[i][j] == num)
            {
                return 0;
            }
        }
    }
    return 1;
}

void printBoard(int board[9][9])
{
    int i,j;
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            printf("%d ",board[i][j]);
        }
        printf("\n");
    }
}

void solveBoard(int board[9][9])
{
    int i,j;
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            if(board[i][j] == 0)
            {
                int num = 1;
                while(!isValid(board,i,j,num))
                {
                    num++;
                }
                board[i][j] = num;
            }
        }
    }
}

int main()
{
    int board[9][9];
    generateBoard(board);
    printBoard(board);
    solveBoard(board);
    printBoard(board);
    return 0;
}