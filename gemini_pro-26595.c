//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 20
#define COLS 20

static bool grid[ROWS][COLS];

static void init_grid(void)
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            grid[i][j] = false;
        }
    }
}

static void print_grid(void)
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            printf("%c", grid[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
}

static int count_neighbors(int x, int y)
{
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++)
    {
        for (int j = y - 1; j <= y + 1; j++)
        {
            if (i < 0 || i >= ROWS || j < 0 || j >= COLS)
            {
                continue;
            }
            if (i == x && j == y)
            {
                continue;
            }
            if (grid[i][j])
            {
                count++;
            }
        }
    }
    return count;
}

static void update_grid(void)
{
    bool new_grid[ROWS][COLS];

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j])
            {
                new_grid[i][j] = (neighbors == 2 || neighbors == 3);
            }
            else
            {
                new_grid[i][j] = (neighbors == 3);
            }
        }
    }

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main(void)
{
    init_grid();
    grid[10][10] = true;
    grid[10][11] = true;
    grid[10][12] = true;
    grid[11][12] = true;
    grid[12][12] = true;

    while (true)
    {
        system("clear");
        print_grid();
        update_grid();
        sleep(1);
    }

    return 0;
}