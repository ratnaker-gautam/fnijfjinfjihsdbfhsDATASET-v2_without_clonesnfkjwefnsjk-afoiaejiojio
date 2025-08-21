//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x = 0, y = 0, direction = 0;
    char key;

    while (1)
    {
        // Display the robot's position
        printf("Robot at (%d, %d)\n", x, y);

        // Get the user's input
        key = getchar();

        // Control the robot's movement
        switch (key)
        {
            case 'w':
                y--;
                direction = 1;
                break;
            case 'a':
                x--;
                direction = 2;
                break;
            case 's':
                y++;
                direction = 3;
                break;
            case 'd':
                x++;
                direction = 4;
                break;
            case 'q':
                exit(0);
                break;
            default:
                printf("Invalid input.\n");
                break;
        }

        // Update the robot's position
        switch (direction)
        {
            case 1:
                printf("Robot moving north.\n");
                break;
            case 2:
                printf("Robot moving west.\n");
                break;
            case 3:
                printf("Robot moving south.\n");
                break;
            case 4:
                printf("Robot moving east.\n");
                break;
        }
    }

    return 0;
}