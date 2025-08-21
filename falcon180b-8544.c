//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIZE 100
#define DROPS 1000

int grid[SIZE][SIZE];
int drops;

void init()
{
    int i,j;
    srand(time(NULL));
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            grid[i][j]=0;
        }
    }
    drops=0;
}

void percolate()
{
    int i,j,k,l;
    for(i=0;i<SIZE;i++)
    {
        if(grid[i][0]==1)
        {
            for(j=0;j<SIZE;j++)
            {
                grid[i][j]=1;
            }
        }
    }
    for(i=0;i<SIZE;i++)
    {
        if(grid[0][i]==1)
        {
            for(j=0;j<SIZE;j++)
            {
                grid[j][i]=1;
            }
        }
    }
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            if(grid[i][j]==1)
            {
                k=i;
                l=j;
                while(k<SIZE && grid[k][j]==1)
                {
                    k++;
                }
                while(l<SIZE && grid[i][l]==1)
                {
                    l++;
                }
                for(int m=k;m<=l;m++)
                {
                    grid[i][m]=1;
                }
            }
        }
    }
}

void printgrid()
{
    int i,j;
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            if(grid[i][j]==1)
            {
                printf("X");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main()
{
    int i;
    init();
    for(i=0;i<DROPS;i++)
    {
        int x=rand()%SIZE;
        int y=rand()%SIZE;
        if(grid[x][y]==0)
        {
            grid[x][y]=1;
            drops++;
        }
    }
    percolate();
    printgrid();
    printf("\n%d drops to percolate\n",drops);
    return 0;
}