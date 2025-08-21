//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int robot_x = 0;
    int robot_y = 0;
    int direction = 0;

    // Initialize the robot's position and direction
    robot_x = 5;
    robot_y = 5;
    direction = 1;

    // Set up the movement loop
    while (1)
    {
        // Move forward
        if (direction == 1)
        {
            robot_x++;
        }

        // Move right
        else if (direction == 2)
        {
            robot_y++;
        }

        // Move backward
        else if (direction == 3)
        {
            robot_x--;
        }

        // Move left
        else if (direction == 4)
        {
            robot_y--;
        }

        // Pause for a while
        sleep(1);

        // Change direction randomly
        direction = rand() % 4;
    }

    return 0;
}