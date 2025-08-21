//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x = 0, y = 0, direction = 0;
    char c;

    while (1)
    {
        c = getchar();

        switch (c)
        {
            case 'w':
                x++;
                break;
            case 'a':
                y--;
                break;
            case 's':
                x--;
                break;
            case 'd':
                y++;
                break;
            case 'q':
                exit(0);
                break;
            default:
                break;
        }

        switch (direction)
        {
            case 0:
                printf("C robot is moving forward.\n");
                break;
            case 1:
                printf("C robot is moving right.\n");
                break;
            case 2:
                printf("C robot is moving backward.\n");
                break;
            case 3:
                printf("C robot is moving left.\n");
                break;
            default:
                break;
        }

        printf("C robot is at (%d, %d).\n", x, y);
    }

    return 0;
}