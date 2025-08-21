//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, m, i, j, x, y, z;
    n = 5;
    m = 5;
    x = 2;
    y = 2;
    z = 3;

    printf("Maze of dimensions (%d x %d) with entry at (%d, %d) and exit at (%d, %d)\n", n, m, x, y, z);

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            int is_wall = 0;
            if (i == 0)
            {
                is_wall = 1;
            }
            else if (i == n - 1)
            {
                is_wall = 1;
            }
            else if (j == 0)
            {
                is_wall = 1;
            }
            else if (j == m - 1)
            {
                is_wall = 1;
            }
            else if (i == x && j == y)
            {
                is_wall = 0;
            }
            else if (i == z && j == z)
            {
                is_wall = 0;
            }
            else
            {
                is_wall = 0;
            }

            if (is_wall)
            {
                printf("#");
            }
            else
            {
                printf(".");
            }
        }

        printf("\n");
    }

    return 0;
}