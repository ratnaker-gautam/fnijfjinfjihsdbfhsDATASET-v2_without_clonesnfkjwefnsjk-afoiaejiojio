//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdlib.h>
#include <stdio.h>

#define GRID_SIZE 10

void drawGrid(int **grid)
{
    for(int r = 0; r < GRID_SIZE; r++)
    {
        for(int c = 0; c < GRID_SIZE; c++)
        {
            printf("%c ", grid[r][c] ? 'O' : '.');
        }
        printf("\n");
    }
}

int main()
{
    int **grid = (int **)malloc(GRID_SIZE * sizeof(int *));
    for(int r = 0; r < GRID_SIZE; r++)
    {
        grid[r] = (int *)malloc(GRID_SIZE * sizeof(int));
    }

    // Randomly initialize the grid
    for(int r = 0; r < GRID_SIZE; r++)
    {
        for(int c = 0; c < GRID_SIZE; c++)
        {
            grid[r][c] = rand() % 2;
        }
    }

    drawGrid(grid);

    // Simulate game of life
    for(int t = 0; t < 10; t++)
    {
        drawGrid(grid);

        for(int r = 0; r < GRID_SIZE; r++)
        {
            for(int c = 0; c < GRID_SIZE; c++)
            {
                int neighbors = 0;
                for(int dr = -1; dr <= 1; dr++)
                {
                    for(int dc = -1; dc <= 1; dc++)
                    {
                        if(grid[r + dr][c + dc] && grid[r + dr][c + dc] != grid[r][c])
                        {
                            neighbors++;
                        }
                    }
                }

                if(grid[r][c] && neighbors < 2)
                {
                    grid[r][c] = 0;
                }
                else if(grid[r][c] && neighbors > 3)
                {
                    grid[r][c] = 0;
                }
                else if(grid[r][c] == 0 && neighbors == 3)
                {
                    grid[r][c] = 1;
                }
            }
        }
    }

    drawGrid(grid);

    free(grid);

    return 0;
}