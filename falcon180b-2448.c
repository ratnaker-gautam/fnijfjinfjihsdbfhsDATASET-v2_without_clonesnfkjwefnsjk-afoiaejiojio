//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 200
#define P 0.5
#define T 100

int grid[N][N];
int count=0;
int top;
int bottom;

void create_grid()
{
    int i,j;
    srand(time(0));
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            grid[i][j]=0;
        }
    }
    top=0;
    bottom=N-1;
}

void display_grid()
{
    int i,j;
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            if(grid[i][j]==1)
            {
                printf("* ");
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void add_water()
{
    int i,j;
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            if(grid[i][j]==0&&i>=top&&i<=bottom)
            {
                if(j==0||grid[i][j-1]==1)
                {
                    grid[i][j]=1;
                    count++;
                }
            }
        }
    }
}

void percolate()
{
    int i,j,k;
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            if(grid[i][j]==1)
            {
                if(i>0&&grid[i-1][j]==0)
                {
                    grid[i-1][j]=1;
                    count++;
                }
                if(j>0&&grid[i][j-1]==0)
                {
                    grid[i][j-1]=1;
                    count++;
                }
                if(i<N-1&&grid[i+1][j]==0)
                {
                    grid[i+1][j]=1;
                    count++;
                }
                if(j<N-1&&grid[i][j+1]==0)
                {
                    grid[i][j+1]=1;
                    count++;
                }
            }
        }
    }
}

void main()
{
    int i,j;
    create_grid();
    while(count<N*N)
    {
        add_water();
        percolate();
        display_grid();
        printf("\n");
        count++;
    }
}