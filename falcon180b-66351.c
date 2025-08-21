//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX 100

int grid[MAX][MAX];
int n,m;
int top,bottom;

void init()
{
    srand(time(NULL));
    n=rand()%MAX+2;
    m=rand()%MAX+2;
    top=0;
    bottom=n-1;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            grid[i][j]=0;
        }
    }
    grid[0][0]=1;
    grid[n-1][m-1]=1;
}

void draw()
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            if(grid[i][j]==1)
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

int count_neighbors(int i,int j)
{
    int count=0;
    if(i>0&&grid[i-1][j]==1)
    {
        count++;
    }
    if(i<n-1&&grid[i+1][j]==1)
    {
        count++;
    }
    if(j>0&&grid[i][j-1]==1)
    {
        count++;
    }
    if(j<m-1&&grid[i][j+1]==1)
    {
        count++;
    }
    return count;
}

void percolate()
{
    int i,j;
    for(i=0;i<n;i++)
    {
        for(j=0;j<m;j++)
        {
            if(grid[i][j]==0)
            {
                int neighbors=count_neighbors(i,j);
                if(neighbors==3)
                {
                    grid[i][j]=1;
                }
            }
        }
    }
}

int main()
{
    init();
    draw();
    printf("Press any key to percolate\n");
    getchar();
    percolate();
    draw();
    return 0;
}