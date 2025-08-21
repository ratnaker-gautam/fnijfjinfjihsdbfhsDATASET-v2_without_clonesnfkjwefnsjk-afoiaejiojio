//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 10

int main()
{
    int speed = 0;
    int direction = 0;

    printf("Press 'w' to go forward, 's' to go back, 'a' to turn left, 'd' to turn right, 'q' to quit.\n");

    while (1)
    {
        char input = getchar();

        switch (input)
        {
            case 'w':
                speed = MAX_SPEED;
                direction = 1;
                break;
            case 's':
                speed = MAX_SPEED;
                direction = -1;
                break;
            case 'a':
                speed = MAX_SPEED / 2;
                direction = -1;
                break;
            case 'd':
                speed = MAX_SPEED / 2;
                direction = 1;
                break;
            case 'q':
                exit(0);
                break;
            default:
                printf("Invalid input.\n");
                break;
        }

        // Simulate driving
        for (int i = 0; i < speed; i++)
        {
            printf("Vroom! Current speed: %d, direction: %d\n", speed, direction);
            sleep(1);
        }

        // Turn
        if (direction == -1)
        {
            printf("Turning left...\n");
            sleep(1);
        }
        else if (direction == 1)
        {
            printf("Turning right...\n");
            sleep(1);
        }
    }

    return 0;
}