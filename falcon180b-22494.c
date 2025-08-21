//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: puzzling
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define ROWS 5
#define COLS 5

int valid(int x, int y)
{
    if(x>=0 && x<ROWS && y>=0 && y<COLS)
        return 1;
    else
        return 0;
}

int check(int x, int y)
{
    if(x==ROWS-1 && y==COLS-1)
        return 1;
    else
        return 0;
}

void printMaze(int maze[ROWS][COLS])
{
    int i,j;
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            if(maze[i][j]==0)
                printf("  ");
            else if(maze[i][j]==1)
                printf("X ");
        }
        printf("\n");
    }
}

int main()
{
    int maze[ROWS][COLS];
    int x,y;
    int startX,startY,endX,endY;

    for(x=0;x<ROWS;x++)
    {
        for(y=0;y<COLS;y++)
        {
            maze[x][y]=1;
        }
    }

    startX=0;
    startY=0;
    endX=ROWS-1;
    endY=COLS-1;

    maze[startX][startY]=0;
    maze[endX][endY]=2;

    int q[100][2];
    int front=-1,rear=-1;

    q[++rear][0]=startX;
    q[rear][1]=startY;

    while(front<rear)
    {
        x=q[++front][0];
        y=q[front][1];

        if(x==endX && y==endY)
        {
            printf("Path Found\n");
            printMaze(maze);
            exit(0);
        }

        if(valid(x+1,y))
        {
            maze[x+1][y]=0;
            q[++rear][0]=x+1;
            q[rear][1]=y;
        }

        if(valid(x,y+1))
        {
            maze[x][y+1]=0;
            q[++rear][0]=x;
            q[rear][1]=y+1;
        }

        if(valid(x-1,y))
        {
            maze[x-1][y]=0;
            q[++rear][0]=x-1;
            q[rear][1]=y;
        }

        if(valid(x,y-1))
        {
            maze[x][y-1]=0;
            q[++rear][0]=x;
            q[rear][1]=y-1;
        }
    }

    printf("No Path Found\n");
    printMaze(maze);

    return 0;
}