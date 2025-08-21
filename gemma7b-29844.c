//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 10

int main()
{
    int speed = 0;
    int direction = 1;
    char command;

    printf("Welcome to the Turbo-RC!\n");
    printf("Press 'w' to go forward, 's' to go back, 'a' to turn left, 'd' to turn right.\n");

    while (1)
    {
        command = getchar();

        switch (command)
        {
            case 'w':
                if (speed < MAX_SPEED)
                {
                    speed++;
                    printf("Speed: %d\n", speed);
                }
                break;
            case 's':
                if (speed > 0)
                {
                    speed--;
                    printf("Speed: %d\n", speed);
                }
                break;
            case 'a':
                direction = -1;
                printf("Direction: Left\n");
                break;
            case 'd':
                direction = 1;
                printf("Direction: Right\n");
                break;
            default:
                printf("Invalid command. Please try again.\n");
                break;
        }

        // Move the vehicle
        printf("Vehicle is moving %d at speed %d.\n", direction, speed);
    }

    return 0;
}