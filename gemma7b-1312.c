//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int i = 0;
    int j = 0;
    int x = 0;
    int y = 0;
    char direction = 'f';

    while (1)
    {
        printf("Press 'q' to quit, any other key to continue:");
        char key = getchar();

        switch (key)
        {
            case 'q':
                exit(0);
            case 'w':
                direction = 'w';
                x++;
                break;
            case 'a':
                direction = 'a';
                y--;
                break;
            case 's':
                direction = 's';
                x--;
                break;
            case 'd':
                direction = 'd';
                y++;
                break;
            default:
                printf("Invalid input.\n");
                break;
        }

        switch (direction)
        {
            case 'w':
                printf("Moving forward...\n");
                break;
            case 'a':
                printf("Moving left...\n");
                break;
            case 's':
                printf("Moving back...\n");
                break;
            case 'd':
                printf("Moving right...\n");
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        printf("Current position: (%d, %d)\n", x, y);
    }
}