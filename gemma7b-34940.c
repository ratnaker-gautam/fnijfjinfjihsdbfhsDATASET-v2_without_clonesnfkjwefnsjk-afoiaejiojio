//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdlib.h>
#include <stdio.h>

void draw_grid(int **grid, int rows, int cols)
{
    for(int r = 0; r < rows; r++)
    {
        for(int c = 0; c < cols; c++)
        {
            printf("%c ", grid[r][c] ? '#' : '.');
        }
        printf("\n");
    }
}

int main()
{
    int rows = 10;
    int cols = 10;
    int **grid = malloc(rows * sizeof(int *) + rows);
    for(int r = 0; r < rows; r++)
    {
        grid[r] = malloc(cols * sizeof(int) + cols);
    }

    // Seed the random number generator
    srand(time(NULL));

    // Generate the initial grid
    for(int r = 0; r < rows; r++)
    {
        for(int c = 0; c < cols; c++)
        {
            grid[r][c] = rand() % 2;
        }
    }

    // Draw the grid
    draw_grid(grid, rows, cols);

    // Simulate the game of life
    for(int t = 0; t < 10; t++)
    {
        // Calculate the next generation of the grid
        for(int r = 0; r < rows; r++)
        {
            for(int c = 0; c < cols; c++)
            {
                int neighbors = 0;
                for(int dr = -1; dr <= 1; dr++)
                {
                    for(int dc = -1; dc <= 1; dc++)
                    {
                        if(grid[r + dr][c + dc] && (dr != 0 || dc != 0))
                        {
                            neighbors++;
                        }
                    }
                }
                if(grid[r][c] && neighbors < 2)
                {
                    grid[r][c] = 0;
                }
                else if(!grid[r][c] && neighbors == 3)
                {
                    grid[r][c] = 1;
                }
            }
        }

        // Draw the grid
        draw_grid(grid, rows, cols);
    }

    // Free the memory allocated for the grid
    for(int r = 0; r < rows; r++)
    {
        free(grid[r]);
    }
    free(grid);

    return 0;
}