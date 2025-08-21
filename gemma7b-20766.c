//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: safe
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

void main()
{
    srand(time(NULL));

    // Create a haunted house
    int house[5][5] = {{0, 0, 0, 0, 0},
                              {0, 1, 0, 0, 0},
                              {0, 0, 1, 0, 0},
                              {0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 1}};

    // Set the haunted house
    house[2][2] = 2;
    house[3][2] = 2;
    house[3][3] = 2;

    // Create a ghostly figure
    int ghost[3] = {0, 0, 0};
    ghost[0] = rand() % 2;
    ghost[1] = rand() % 2;
    ghost[2] = rand() % 2;

    // Move the ghostly figure
    ghost[0] = rand() % 2;
    ghost[1] = rand() % 2;
    ghost[2] = rand() % 2;

    // Turn on the lights
    int light = 1;

    // While the lights are on
    while (light)
    {
        // Print the haunted house
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                if (house[r][c] == 1)
                {
                    printf(" ");
                }
                else if (house[r][c] == 2)
                {
                    printf("O ");
                }
                else
                {
                    printf(". ");
                }
            }
            printf("\n");
        }

        // Move the ghostly figure
        ghost[0] = rand() % 2;
        ghost[1] = rand() % 2;
        ghost[2] = rand() % 2;

        // If the ghostly figure is in the haunted house
        if (ghost[0] == house[ghost[1]][ghost[2]])
        {
            // Turn off the lights
            light = 0;
        }
    }

    // Print the end message
    printf("The ghostly figure has left the haunted house.\n");
}