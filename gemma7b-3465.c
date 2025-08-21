//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int key_input;
    char direction;

    // Initialize robot position
    int x = 0;
    int y = 0;

    // Loop until the user enters 'q'
    while (1)
    {
        // Get the user input
        key_input = getchar();

        // Check if the user has entered 'q'
        if (key_input == 113)
        {
            break;
        }

        // Convert the user input into a direction
        direction = key_input - 97;

        // Move the robot
        switch (direction)
        {
            case 0:
                x++;
                break;
            case 1:
                y++;
                break;
            case 2:
                x--;
                break;
            case 3:
                y--;
                break;
        }

        // Print the robot's position
        printf("Robot position: (%d, %d)\n", x, y);
    }

    // Print a goodbye message
    printf("Goodbye, my dear robot!\n");

    return 0;
}