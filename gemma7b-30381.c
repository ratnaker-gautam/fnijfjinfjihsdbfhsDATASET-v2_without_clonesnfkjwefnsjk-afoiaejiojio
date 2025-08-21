//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    int x = 0, y = 0, dir = 0;
    char cmd = ' ';

    srand(time(NULL));

    while (1)
    {
        // Randomly select a direction
        dir = rand() % 4;

        // Move in the chosen direction
        switch (dir)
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
        printf("x: %d, y: %d\n", x, y);

        // Pause for a random amount of time
        sleep(rand() % 5);

        // Check if the robot has reached the edge of the grid
        if (x == 5 || x == -5 || y == 5 || y == -5)
        {
            // Change direction and move back to the center
            dir = rand() % 4;
            switch (dir)
            {
                case 0:
                    x--;
                    break;
                case 1:
                    y--;
                    break;
                case 2:
                    x++;
                    break;
                case 3:
                    y++;
                    break;
            }
        }

        // Get the next command from the user
        cmd = getchar();

        // Check if the user wants to quit
        if (cmd == 'q')
        {
            break;
        }
    }

    return 0;
}