//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int drops;
double threshold;

void init_grid()
{
    int i, j;
    for(i = 0; i < ROWS; i++)
    {
        for(j = 0; j < COLS; j++)
        {
            grid[i][j] = 0;
        }
    }
}

void display_grid()
{
    int i, j;
    for(i = 0; i < ROWS; i++)
    {
        for(j = 0; j < COLS; j++)
        {
            if(grid[i][j] == 1)
            {
                printf("X ");
            }
            else
            {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col)
{
    int count = 0;
    if(row > 0 && grid[row-1][col] == 1)
    {
        count++;
    }
    if(row < ROWS-1 && grid[row+1][col] == 1)
    {
        count++;
    }
    if(col > 0 && grid[row][col-1] == 1)
    {
        count++;
    }
    if(col < COLS-1 && grid[row][col+1] == 1)
    {
        count++;
    }
    return count;
}

void percolate(int row, int col)
{
    int i, j;
    for(i = 0; i < ROWS; i++)
    {
        for(j = 0; j < COLS; j++)
        {
            if(grid[i][j] == 0 && count_neighbors(i, j) == 1)
            {
                grid[i][j] = 1;
            }
        }
    }
}

int main()
{
    srand(time(NULL));
    init_grid();
    int i;
    for(i = 0; i < DROPS; i++)
    {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if(grid[row][col] == 0)
        {
            grid[row][col] = 1;
        }
    }
    display_grid();
    int open_cells = 0;
    int closed_cells = 0;
    while(open_cells > 0)
    {
        open_cells = 0;
        closed_cells = 0;
        for(i = 0; i < ROWS; i++)
        {
            for(int j = 0; j < COLS; j++)
            {
                if(grid[i][j] == 0)
                {
                    closed_cells++;
                }
                else if(grid[i][j] == 1)
                {
                    open_cells++;
                }
            }
        }
        printf("Open Cells: %d, Closed Cells: %d\n", open_cells, closed_cells);
        if(open_cells > 0)
        {
            percolate(rand() % ROWS, rand() % COLS);
        }
    }
    double perc = ((double)open_cells / (ROWS * COLS)) * 100;
    printf("Percolation Threshold Reached: %.2f%%\n", perc);
    return 0;
}