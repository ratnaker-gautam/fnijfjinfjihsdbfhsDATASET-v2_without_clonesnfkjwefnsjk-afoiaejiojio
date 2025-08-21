//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30

int grid[HEIGHT][WIDTH];
int top[WIDTH];
int bottom[WIDTH];
int num_sites;
int num_filled;

void init()
{
    int i, j;
    srand(time(NULL));
    num_sites = 0;
    for (i = 0; i < WIDTH; i++)
    {
        top[i] = -1;
        bottom[i] = -1;
    }
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            grid[i][j] = rand() % 2; // initialize with random values
            if (grid[i][j] == 1)
            {
                num_sites++;
            }
        }
    }
}

void print_grid()
{
    int i, j;
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            if (grid[i][j] == 1)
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

void percolate()
{
    int i, j, k, l;
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            if (grid[i][j] == 1)
            {
                if (top[j] == -1)
                {
                    top[j] = i;
                }
                else
                {
                    bottom[j] = i;
                }
            }
        }
    }
    for (i = 0; i < WIDTH; i++)
    {
        if (top[i]!= -1 && bottom[i]!= -1)
        {
            for (j = top[i]; j <= bottom[i]; j++)
            {
                grid[j][i] = 1;
            }
        }
    }
}

int main()
{
    int i, j;
    init();
    print_grid();
    percolate();
    print_grid();
    printf("Number of sites: %d\n", num_sites);
    printf("Number of filled sites: %d\n", num_filled);
    return 0;
}