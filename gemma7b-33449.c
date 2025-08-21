//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACK 3

int main()
{
    int direction = 0;
    int speed = 10;

    while (1)
    {
        char command = getchar();

        switch (command)
        {
            case 'w':
                direction = FORWARD;
                break;
            case 'a':
                direction = LEFT;
                break;
            case 's':
                direction = BACK;
                break;
            case 'd':
                direction = RIGHT;
                break;
            case 'q':
                exit(0);
                break;
            default:
                break;
        }

        switch (direction)
        {
            case FORWARD:
                printf("Vehicle moving forward at speed %d.\n", speed);
                break;
            case LEFT:
                printf("Vehicle moving left at speed %d.\n", speed);
                break;
            case BACK:
                printf("Vehicle moving back at speed %d.\n", speed);
                break;
            case RIGHT:
                printf("Vehicle moving right at speed %d.\n", speed);
                break;
            default:
                break;
        }
    }

    return 0;
}