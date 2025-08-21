//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int direction = 0;
    int speed = 0;

    printf("Remote Control Vehicle Simulation\n");

    while (1)
    {
        char input = getchar();

        switch (input)
        {
            case 'w':
                direction = 1;
                speed = 5;
                break;
            case 'a':
                direction = -1;
                speed = 5;
                break;
            case 's':
                direction = 0;
                speed = 0;
                break;
            case 'd':
                direction = 1;
                speed = 2;
                break;
            case 'f':
                direction = -1;
                speed = 2;
                break;
            default:
                break;
        }

        if (direction != 0)
        {
            printf("Vehicle moving in direction %d at speed %d\n", direction, speed);
        }
        else
        {
            printf("Vehicle stopped\n");
        }

        if (input == 'q')
        {
            break;
        }
    }

    return 0;
}