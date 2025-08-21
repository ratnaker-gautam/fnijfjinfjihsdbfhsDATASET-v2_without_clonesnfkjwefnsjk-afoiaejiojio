//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int x_coord = 0;
    int y_coord = 0;
    int direction = 0;

    // Initialize the random number generator
    srand(time(NULL));

    // Loop until the user presses the quit button
    while (1)
    {
        // Get the user's input
        char input = getchar();

        // Check if the user wants to quit
        if (input == 'q')
        {
            break;
        }

        // Move the vehicle
        switch (direction)
        {
            case 0:
                x_coord++;
                break;
            case 1:
                y_coord++;
                break;
            case 2:
                x_coord--;
                break;
            case 3:
                y_coord--;
                break;
        }

        // Print the vehicle's position
        printf("The vehicle is at (%d, %d).\n", x_coord, y_coord);

        // Randomly change the direction of the vehicle
        direction = rand() % 4;
    }

    return 0;
}