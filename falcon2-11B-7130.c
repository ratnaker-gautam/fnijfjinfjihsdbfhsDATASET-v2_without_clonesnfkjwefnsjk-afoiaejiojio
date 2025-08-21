//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: mind-bending
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main()
{
    srand(time(0));
    int grid[100][100];
    int i, j, k, m, n;
    for(i=0; i<100; i++)
    {
        for(j=0; j<100; j++)
        {
            grid[i][j] = 0;
        }
    }
    for(i=0; i<100; i++)
    {
        for(j=0; j<100; j++)
        {
            if(rand() % 100 < 5)
            {
                grid[i][j] = 1;
            }
        }
    }
    for(i=0; i<100; i++)
    {
        for(j=0; j<100; j++)
        {
            if(grid[i][j] == 1)
            {
                for(k=i-1; k<=i+1; k++)
                {
                    for(m=j-1; m<=j+1; m++)
                    {
                        if(k >= 0 && k < 100 && m >= 0 && m < 100)
                        {
                            grid[k][m] = 1;
                        }
                    }
                }
            }
        }
    }
    for(i=0; i<100; i++)
    {
        for(j=0; j<100; j++)
        {
            if(grid[i][j] == 1)
            {
                printf("1");
            }
            else
            {
                printf("0");
            }
        }
        printf("\n");
    }
    return 0;
}