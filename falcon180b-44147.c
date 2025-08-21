//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define GRID_SIZE WIDTH * HEIGHT

void init_grid(int grid[GRID_SIZE])
{
    int i;
    for (i = 0; i < GRID_SIZE; i++)
    {
        grid[i] = rand() % 2;
    }
}

void print_grid(int grid[GRID_SIZE])
{
    int i;
    for (i = 0; i < GRID_SIZE; i++)
    {
        printf("%d ", grid[i]);
    }
    printf("\n");
}

void next_generation(int grid[GRID_SIZE])
{
    int new_grid[GRID_SIZE];
    int i, j, count;

    for (i = 0; i < GRID_SIZE; i++)
    {
        count = 0;

        for (j = -1; j <= 1; j++)
        {
            int x = (i + j) % HEIGHT;
            int y = (i + j + 2) % WIDTH;

            if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH)
            {
                count += grid[x * WIDTH + y];
            }
        }

        if (grid[i] == 1 && (count < 2 || count > 3))
        {
            new_grid[i] = 0;
        }
        else if (grid[i] == 0 && count == 3)
        {
            new_grid[i] = 1;
        }
        else
        {
            new_grid[i] = grid[i];
        }
    }

    for (i = 0; i < GRID_SIZE; i++)
    {
        grid[i] = new_grid[i];
    }
}

int main(int argc, char *argv[])
{
    srand(time(NULL));
    int grid[GRID_SIZE];

    init_grid(grid);
    print_grid(grid);

    int generation = 0;
    while (1)
    {
        next_generation(grid);
        print_grid(grid);
        generation++;

        if (generation == 100)
        {
            break;
        }
    }

    return 0;
}