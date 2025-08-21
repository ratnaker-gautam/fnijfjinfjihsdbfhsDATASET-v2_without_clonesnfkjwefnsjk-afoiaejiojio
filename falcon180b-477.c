//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: recursive
#include<stdio.h>
#include<stdlib.h>

#define ROWS 5
#define COLS 5

int maze[ROWS][COLS] = {{1, 1, 1, 1, 1}, {1, 0, 0, 0, 1}, {1, 1, 0, 0, 1}, {1, 0, 1, 0, 1}, {1, 1, 1, 1, 1}};

void printMaze(int maze[ROWS][COLS])
{
    int i, j;
    for(i=0; i<ROWS; i++)
    {
        for(j=0; j<COLS; j++)
        {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y, int maze[ROWS][COLS])
{
    if(x>=0 && x<ROWS && y>=0 && y<COLS && maze[x][y]==1)
        return 1;
    else
        return 0;
}

void solveMaze(int maze[ROWS][COLS], int x, int y)
{
    int i, j;
    if(x==ROWS-1 && y==COLS-1)
    {
        printf("Route Found!\n");
        return;
    }
    if(isValid(x, y, maze))
    {
        maze[x][y] = 0;
        if(isValid(x, y-1, maze))
        {
            solveMaze(maze, x, y-1);
        }
        else if(isValid(x-1, y, maze))
        {
            solveMaze(maze, x-1, y);
        }
        else if(isValid(x+1, y, maze))
        {
            solveMaze(maze, x+1, y);
        }
        else if(isValid(x, y+1, maze))
        {
            solveMaze(maze, x, y+1);
        }
        maze[x][y] = 1;
    }
    else
    {
        solveMaze(maze, x, y);
    }
}

int main()
{
    solveMaze(maze, 0, 0);
    printMaze(maze);
    return 0;
}