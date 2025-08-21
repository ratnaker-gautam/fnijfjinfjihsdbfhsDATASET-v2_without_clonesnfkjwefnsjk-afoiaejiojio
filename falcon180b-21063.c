//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 50

void init(int board[SIZE][SIZE]);
void print_board(int board[SIZE][SIZE]);
void next_gen(int board[SIZE][SIZE]);

int main()
{
    int board[SIZE][SIZE];
    int i,j,gen=0;
    srand(time(NULL));

    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            board[i][j]=rand()%2;
        }
    }

    while(1)
    {
        system("clear");
        printf("Generation %d\n",gen);
        print_board(board);
        next_gen(board);
        gen++;
        usleep(100000);
    }

    return 0;
}

void init(int board[SIZE][SIZE])
{
    int i,j;
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            board[i][j]=0;
        }
    }
}

void print_board(int board[SIZE][SIZE])
{
    int i,j;
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            if(board[i][j]==1)
                printf("*");
            else
                printf(".");
        }
        printf("\n");
    }
}

void next_gen(int board[SIZE][SIZE])
{
    int i,j,count=0;
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            count=0;
            if(board[i][j]==1)
            {
                if(i>0 && board[i-1][j]==1)
                    count++;
                if(i<SIZE-1 && board[i+1][j]== 1)
                    count++;
                if(j>0 && board[i][j-1]==1)
                    count++;
                if(j<SIZE-1 && board[i][j+1]==1)
                    count++;
            }
            else
            {
                if(count!=2 && count!=3)
                    board[i][j]=1;
            }
        }
    }
}