//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x = 0, y = 0, direction = 0;

    while (1)
    {
        // Get user input
        char input = getchar();

        // Control robot movement
        switch (input)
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
            default:
                break;
        }

        // Print robot position
        printf("Robot position: (%d, %d)\n", x, y);

        // Update direction
        switch (direction)
        {
            case 0:
                direction = 1;
                break;
            case 1:
                direction = 2;
                break;
            case 2:
                direction = 3;
                break;
            case 3:
                direction = 0;
                break;
            default:
                break;
        }
    }

    return 0;
}