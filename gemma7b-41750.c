//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 10

int main()
{
    int speed = 0;
    char direction = 'f';

    printf("Welcome to the wild ride!\n");

    while (1)
    {
        char input = getchar();

        switch (input)
        {
            case 'w':
                speed++;
                if (speed > MAX_SPEED)
                    speed = MAX_SPEED;
                direction = 'f';
                break;
            case 'a':
                speed--;
                if (speed < 0)
                    speed = 0;
                direction = 'l';
                break;
            case 's':
                speed = 0;
                direction = 'p';
                break;
            case 'd':
                speed++;
                if (speed > MAX_SPEED)
                    speed = MAX_SPEED;
                direction = 'r';
                break;
            case 'q':
                printf("Thank you for joining the ride!\n");
                exit(0);
                break;
            default:
                printf("Invalid input. Please try again.\n");
                break;
        }

        printf("Current speed: %d, Direction: %c\n", speed, direction);
    }

    return 0;
}