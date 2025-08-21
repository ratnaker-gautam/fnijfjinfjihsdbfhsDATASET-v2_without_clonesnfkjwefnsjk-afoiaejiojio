//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int x = 0, y = 0, direction = 0;
    char key;

    while (1)
    {
        // Update the robot's position
        x++; y++;

        // Draw the robot
        printf("R");

        // Move the robot in a circular pattern
        switch (direction)
        {
            case 0:
                printf("U");
                direction = 1;
                break;
            case 1:
                printf("R");
                direction = 2;
                break;
            case 2:
                printf("D");
                direction = 3;
                break;
            case 3:
                printf("L");
                direction = 0;
                break;
        }

        // Get the next key press
        key = getchar();

        // Check if the key press is the escape key
        if (key == 27)
        {
            break;
        }
    }

    return 0;
}