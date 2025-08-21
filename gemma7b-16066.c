//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: beginner-friendly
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
        char input = getchar();

        switch (input)
        {
            case 'a':
                direction = LEFT;
                break;
            case 'd':
                direction = RIGHT;
                break;
            case 'w':
                direction = FORWARD;
                break;
            case 's':
                direction = BACK;
                break;
            default:
                direction = 0;
                break;
        }

        switch (direction)
        {
            case LEFT:
                printf("Moving left...\n");
                break;
            case RIGHT:
                printf("Moving right...\n");
                break;
            case FORWARD:
                printf("Moving forward...\n");
                break;
            case BACK:
                printf("Moving back...\n");
                break;
            default:
                printf("Not moving...\n");
                break;
        }

        speed = 10;
    }

    return 0;
}