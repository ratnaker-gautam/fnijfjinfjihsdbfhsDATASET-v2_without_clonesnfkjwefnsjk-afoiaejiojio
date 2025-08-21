//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 10

void createMaze(int maze[N][N]);
void printMaze(int maze[N][N]);
int checkExit(int maze[N][N], int x, int y);

int main()
{
    int maze[N][N];
    srand(time(NULL));
    createMaze(maze);
    printMaze(maze);
    return 0;
}

void createMaze(int maze[N][N])
{
    int x, y, count = 0;
    for(int i=0; i<N; i++)
    {
        for(int j=0; j<N; j++)
        {
            maze[i][j] = 1;
        }
    }
    count = rand()%N;
    int startX = rand()%N;
    int startY = rand()%N;
    maze[startX][startY] = 0;
    while(count--)
    {
        x = rand()%N;
        y = rand()%N;
        if(maze[x][y] == 1 && (x!= startX || y!= startY))
        {
            maze[x][y] = 0;
            if(x > startX)
            {
                maze[x-1][y] = 0;
            }
            else if(x < startX)
            {
                maze[x+1][y] = 0;
            }
            if(y > startY)
            {
                maze[x][y-1] = 0;
            }
            else if(y < startY)
            {
                maze[x][y+1] = 0;
            }
        }
    }
}

void printMaze(int maze[N][N])
{
    for(int i=0; i<N; i++)
    {
        for(int j=0; j<N; j++)
        {
            if(maze[i][j] == 1)
            {
                printf("X ");
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int checkExit(int maze[N][N], int x, int y)
{
    if(x == N-1 && y == N-1)
    {
        return 1;
    }
    else if(x == 0 && y == 0)
    {
        return 1;
    }
    else if(x == N-1 && y == 0)
    {
        return 1;
    }
    else if(x == 0 && y == N-1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}