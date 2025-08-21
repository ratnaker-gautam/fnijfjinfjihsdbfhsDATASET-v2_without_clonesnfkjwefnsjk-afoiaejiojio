//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");

    // Seed the random number generator
    srand(time(NULL));

    // Create a garden
    int garden[5][5] = {{0, 0, 0, 0, 0},
                              {0, 1, 1, 1, 0},
                              {0, 1, 1, 1, 0},
                              {0, 1, 1, 1, 0},
                              {0, 0, 0, 0, 0}};

    // Print the garden
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            printf("%d ", garden[r][c]);
        }
        printf("\n");
    }

    // Plant a flower
    garden[2][2] = 2;

    // Print the garden again
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            printf("%d ", garden[r][c]);
        }
        printf("\n");
    }

    // Water the flower
    garden[2][2]++;

    // Print the garden a final time
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            printf("%d ", garden[r][c]);
        }
        printf("\n");
    }

    return 0;
}