//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROW 20
#define COL 30
#define P 0.5
#define T 0.1
#define B 0.1
#define L 0.5

int grid[ROW][COL];
int count = 0;

void init_grid()
{
    int i,j;
    for(i=0;i<ROW;i++)
    {
        for(j=0;j<COL;j++)
        {
            grid[i][j] = 0;
        }
    }
}

void add_wall(int x,int y)
{
    int i,j;
    if(x>0)
    {
        grid[x-1][y] = 1;
    }
    if(x<ROW-1)
    {
        grid[x+1][y] = 1;
    }
    if(y>0)
    {
        grid[x][y-1] = 1;
    }
    if(y<COL-1)
    {
        grid[x][y+1] = 1;
    }
}

void percolate()
{
    int i,j;
    for(i=0;i<ROW;i++)
    {
        for(j=0;j<COL;j++)
        {
            if(grid[i][j] == 1)
            {
                add_wall(i,j);
            }
        }
    }
}

void display_grid()
{
    int i,j;
    for(i=0;i<ROW;i++)
    {
        for(j=0;j<COL;j++)
        {
            if(grid[i][j] == 0)
            {
                printf(" ");
            }
            else
            {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main()
{
    int i,j;
    srand(time(NULL));
    init_grid();
    for(i=0;i<ROW;i++)
    {
        for(j=0;j<COL;j++)
        {
            if(i==0 || i==ROW-1 || j==0 || j==COL-1)
            {
                grid[i][j] = 1;
            }
        }
    }
    for(i=0;i<ROW;i++)
    {
        for(j=0;j<COL;j++)
        {
            if(grid[i][j] == 0)
            {
                add_wall(i,j);
            }
        }
    }
    display_grid();
    return 0;
}