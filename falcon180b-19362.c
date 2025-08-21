//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define PROBABILITY 0.5

int main()
{
    int i, j, k;
    int grid[MAX][MAX];
    int num_filled = 0;
    int num_checked = 0;
    int num_visited = 0;
    int num_percolated = 0;
    int num_iterations = 0;
    double probability;
    srand(time(NULL));

    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            grid[i][j] = 0;
        }
    }

    for(i = 0; i < MAX; i++)
    {
        grid[i][0] = 1;
    }

    for(j = 0; j < MAX; j++)
    {
        grid[0][j] = 1;
    }

    for(k = 0; k < MAX; k++)
    {
        printf("\n");
        for(i = 0; i < MAX; i++)
        {
            for(j = 0; j < MAX; j++)
            {
                if(grid[i][j] == 1)
                {
                    printf("*");
                }
                else
                {
                    printf(" ");
                }
            }
        }
    }

    while(num_percolated == 0)
    {
        probability = (double)rand() / RAND_MAX;
        if(probability <= PROBABILITY)
        {
            i = rand() % MAX;
            j = rand() % MAX;

            if((i > 0 && grid[i-1][j] == 1) || (i < MAX-1 && grid[i+1][j] == 1) || (j > 0 && grid[i][j-1] == 1) || (j < MAX-1 && grid[i][j+1] == 1))
            {
                grid[i][j] = 1;
                num_filled++;
            }
        }
        else
        {
            i = rand() % MAX;
            j = rand() % MAX;

            if(grid[i][j] == 0)
            {
                grid[i][j] = 1;
                num_filled++;
            }
        }

        num_iterations++;

        if(num_iterations == MAX * MAX)
        {
            break;
        }
    }

    printf("\n");
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            if(grid[i][j] == 1)
            {
                printf("*");
            }
            else
            {
                printf(" ");
            }
        }
    }

    return 0;
}