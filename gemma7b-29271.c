//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int x = 0, y = 0, direction = 0;

    while (1)
    {
        // Get input from the user
        char input = getchar();

        // Control the C Robot
        switch (input)
        {
            case 'w':
                y--;
                break;
            case 'a':
                x--;
                break;
            case 's':
                y++;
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

        // Draw the C Robot
        printf("(");
        printf("%d", x);
        printf(", ");
        printf("%d", y);
        printf(")\n", direction);

        // Update the direction of the C Robot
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
}