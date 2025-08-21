//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000

int grid[SIZE][SIZE];
int num_filled;

void init()
{
    srand(time(NULL));
    for(int i=0; i<SIZE; i++)
    {
        for(int j=0; j<SIZE; j++)
        {
            grid[i][j] = 0;
        }
    }
    num_filled = 0;
}

void draw()
{
    for(int i=0; i<SIZE; i++)
    {
        for(int j=0; j<SIZE; j++)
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
        printf("\n");
    }
}

int count_neighbors(int x, int y)
{
    int count = 0;
    if(x > 0 && grid[x-1][y] == 1)
    {
        count++;
    }
    if(x < SIZE-1 && grid[x+1][y] == 1)
    {
        count++;
    }
    if(y > 0 && grid[x][y-1] == 1)
    {
        count++;
    }
    if(y < SIZE-1 && grid[x][y+1] == 1)
    {
        count++;
    }
    return count;
}

int percolate()
{
    int x, y;
    for(int i=0; i<DROPS; i++)
    {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if(grid[x][y] == 0 && count_neighbors(x, y) == 1)
        {
            grid[x][y] = 1;
            num_filled++;
        }
    }
    return num_filled;
}

int main()
{
    init();
    int drops = 0;
    while(num_filled < SIZE*SIZE/2)
    {
        drops += percolate();
        draw();
    }
    printf("The system percolates after %d drops.\n", drops);
    return 0;
}