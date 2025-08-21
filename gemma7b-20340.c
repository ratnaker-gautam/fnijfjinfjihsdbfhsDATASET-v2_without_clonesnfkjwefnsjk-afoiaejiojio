//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>

int main()
{
    int grid[20][20] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
    int x, y;
    int next_grid[20][20] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            next_grid[x][y] = grid[x][y];
        }
    }

    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            if (grid[x][y] == 1)
            {
                int neighbors = 0;
                for (int dx = -1; dx <= 1; dx++)
                {
                    for (int dy = -1; dy <= 1; dy++)
                    {
                        if (x + dx >= 0 && x + dx < 20 && y + dy >= 0 && y + dy < 20 && grid[x + dx][y + dy] == 1)
                        {
                            neighbors++;
                        }
                    }
                }

                if (neighbors < 2 || neighbors > 3)
                {
                    next_grid[x][y] = 0;
                }
            }
        }
    }

    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            grid[x][y] = next_grid[x][y];
        }
    }

    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            if (grid[x][y] == 1)
            {
                printf("%c", '*');
            }
            else
            {
                printf("%c", '.');
            }
        }
        printf("\n");
    }

    return 0;
}