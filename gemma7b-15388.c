//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x = 0, y = 0, direction = 0;
    char key;

    while (1)
    {
        // Get the key pressed
        key = getchar();

        // Control the robot
        switch (key)
        {
            case 'w':
                y++;
                break;
            case 'a':
                x--;
                break;
            case 's':
                y--;
                break;
            case 'd':
                x++;
                break;
            case 'q':
                exit(0);
                break;
        }

        // Draw the robot
        printf("R(%d, %d)\n", x, y);

        // Update the direction
        switch (key)
        {
            case 'w':
                direction = 0;
                break;
            case 'a':
                direction = 1;
                break;
            case 's':
                direction = 2;
                break;
            case 'd':
                direction = 3;
                break;
        }
    }

    return 0;
}