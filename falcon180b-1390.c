//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define N 50
#define T 10

int percolate(int board[N][N], int x, int y)
{
    if(x<0 || x>=N || y<0 || y>=N)
        return 0;
    if(board[x][y] == -1)
        return 0;
    if(board[x][y] == 1)
        return 1;
    if(board[x][y] == 0)
    {
        board[x][y] = -1;
        int count = 0;
        if(x>0 && board[x-1][y] == 1)
            count++;
        if(x<N-1 && board[x+1][y] == 1)
            count++;
        if(y>0 && board[x][y-1] == 1)
            count++;
        if(y<N-1 && board[x][y+1] == 1)
            count++;
        if(count == 1)
        {
            board[x][y] = 1;
            return 1;
        }
        else
            return 0;
    }
}

void percolate_all(int board[N][N])
{
    int i, j;
    for(i=0; i<N; i++)
        for(j=0; j<N; j++)
            if(percolate(board, i, j))
                board[i][j] = 1;
}

int main()
{
    srand(time(NULL));
    int board[N][N];
    for(int i=0; i<N; i++)
        for(int j=0; j<N; j++)
            board[i][j] = rand()%2;
    for(int i=0; i<T; i++)
    {
        percolate_all(board);
        printf("\n");
        for(int j=0; j<N; j++)
        {
            for(int k=0; k<N; k++)
            {
                if(board[j][k] == 1)
                    printf("X");
                else
                    printf("-");
            }
            printf("\n");
        }
    }
    return 0;
}