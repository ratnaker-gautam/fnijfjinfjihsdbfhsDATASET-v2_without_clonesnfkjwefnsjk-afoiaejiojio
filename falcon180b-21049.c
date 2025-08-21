//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scientific
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define TRUE 1
#define FALSE 0
#define SIZE 100

int board[SIZE][SIZE];

void initBoard(void)
{
    int i, j;
    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            board[i][j] = FALSE;
        }
    }
}

void printBoard(void)
{
    int i, j;
    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if(board[i][j])
            {
                printf("*");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y)
{
    int count = 0;
    int i, j;
    for(i=-1; i<=1; i++)
    {
        for(j=-1; j<=1; j++)
        {
            if((i!= 0 || j!= 0) && board[(x+i+SIZE)%SIZE][(y+j+SIZE)%SIZE])
            {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration(void)
{
    int i, j;
    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            int neighbors = countNeighbors(i, j);
            if(board[i][j])
            {
                if(neighbors < 2)
                {
                    board[i][j] = FALSE;
                }
                else if(neighbors > 3)
                {
                    board[i][j] = FALSE;
                }
                else
                {
                    board[i][j] = TRUE;
                }
            }
            else
            {
                if(neighbors == 3)
                {
                    board[i][j] = TRUE;
                }
            }
        }
    }
}

int main(void)
{
    srand(time(NULL));
    initBoard();
    while(1)
    {
        system("clear");
        printBoard();
        nextGeneration();
        usleep(100000);
    }
    return 0;
}