//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: romantic
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20

#define DELAY 100

int main()
{
    int **grid = (int**)malloc(ROWS * sizeof(int*));
    for (int r = 0; r < ROWS; r++)
    {
        grid[r] = (int*)malloc(COLS * sizeof(int));
    }

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            grid[r][c] = 0;
        }
    }

    srand(time(NULL));

    int num_drops = 10;
    for (int i = 0; i < num_drops; i++)
    {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        grid[row][col] = 1;
    }

    int steps = 0;
    while (!all_dry(grid))
    {
        step_simulation(grid);
        steps++;
    }

    printf("Number of steps: %d\n", steps);

    for (int r = 0; r < ROWS; r++)
    {
        free(grid[r]);
    }
    free(grid);

    return 0;
}

int all_dry(int **grid)
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (grid[r][c] == 2)
            {
                return 0;
            }
        }
    }

    return 1;
}

void step_simulation(int **grid)
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (grid[r][c] == 1)
            {
                spread_moisture(grid, r, c);
            }
        }
    }
}

void spread_moisture(int **grid, int r, int c)
{
    if (grid[r][c] == 2)
    {
        return;
    }

    grid[r][c] = 2;

    if (r > 0)
    {
        spread_moisture(grid, r - 1, c);
    }
    if (c > 0)
    {
        spread_moisture(grid, r, c - 1);
    }
    if (r < ROWS - 1)
    {
        spread_moisture(grid, r + 1, c);
    }
    if (c < COLS - 1)
    {
        spread_moisture(grid, r, c + 1);
    }
}