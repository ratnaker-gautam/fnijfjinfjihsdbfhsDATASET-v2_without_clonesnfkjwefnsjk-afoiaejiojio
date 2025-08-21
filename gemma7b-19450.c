//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void traverse_galaxy(int seed);

int main()
{
    int seed = time(NULL);
    traverse_galaxy(seed);
    return 0;
}

void traverse_galaxy(int seed)
{
    srand(seed);

    // Create a 10x10 grid of stars
    int stars[10][10] = {0};
    for (int x = 0; x < 10; x++)
    {
        for (int y = 0; y < 10; y++)
        {
            stars[x][y] = rand() % 2;
        }
    }

    // Draw the stars
    for (int x = 0; x < 10; x++)
    {
        for (int y = 0; y < 10; y++)
        {
            if (stars[x][y] == 1)
            {
                printf("* ");
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }

    // Find the center of the galaxy
    int center_x = rand() % 10;
    int center_y = rand() % 10;

    // Plot the center of the galaxy
    printf("The center of the galaxy is at (%d, %d).", center_x, center_y);
}