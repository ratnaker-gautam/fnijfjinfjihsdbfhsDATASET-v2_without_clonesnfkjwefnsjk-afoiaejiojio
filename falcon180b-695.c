//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROWS 5
#define COLS 5

// Function to initialize the board with numbers from 1 to 25
void initBoard(int board[ROWS][COLS])
{
    int i,j;
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            board[i][j] = (i*ROWS)+j+1;
        }
    }
}

// Function to check if a number exists in the row
int checkRow(int board[ROWS][COLS],int num,int row)
{
    int i;
    for(i=0;i<COLS;i++)
    {
        if(board[row][i] == num)
            return 1;
    }
    return 0;
}

// Function to check if a number exists in the column
int checkCol(int board[ROWS][COLS],int num,int col)
{
    int i;
    for(i=0;i<ROWS;i++)
    {
        if(board[i][col] == num)
            return 1;
    }
    return 0;
}

// Function to check if a number exists in the diagonal from top left to bottom right
int checkDiag(int board[ROWS][COLS],int num)
{
    int i;
    for(i=0;i<ROWS;i++)
    {
        if(board[i][i] == num)
            return 1;
    }
    return 0;
}

// Function to check if a number exists in the diagonal from top right to bottom left
int checkDiag2(int board[ROWS][COLS],int num)
{
    int i;
    for(i=0;i<ROWS;i++)
    {
        if(board[i][COLS-1-i] == num)
            return 1;
    }
    return 0;
}

// Function to print the board
void printBoard(int board[ROWS][COLS])
{
    int i,j;
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            printf("%d ",board[i][j]);
        }
        printf("\n");
    }
}

// Function to play the game
void playGame(int board[ROWS][COLS])
{
    int i,j,num,flag=0;
    srand(time(NULL));
    int randNum = rand() % 25 + 1;
    board[0][0] = randNum;
    printf("The first number is %d\n",randNum);
    for(i=1;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            num = (i*ROWS)+j+1;
            if(checkRow(board,num,i) || checkCol(board,num,j) || checkDiag(board,num) || checkDiag2(board,num))
            {
                flag = 1;
                break;
            }
            else
            {
                board[i][j] = num;
            }
        }
        if(flag)
            break;
    }
    if(flag)
        printf("Bingo!\n");
    else
        printf("No Bingo!\n");
}

int main()
{
    int board[ROWS][COLS];
    initBoard(board);
    printBoard(board);
    playGame(board);
    return 0;
}