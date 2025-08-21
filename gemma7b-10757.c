//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define DELAY 50

int main()
{
    int speed = 0, direction = 0, timer = 0;

    while (1)
    {
        // Read input from the controller
        char input = getchar();

        switch (input)
        {
            case 'w':
                speed = MAX_SPEED;
                direction = 0;
                break;
            case 'a':
                speed = MAX_SPEED;
                direction = 90;
                break;
            case 's':
                speed = MAX_SPEED;
                direction = 180;
                break;
            case 'd':
                speed = MAX_SPEED;
                direction = 270;
                break;
            case 'q':
                speed = 0;
                direction = 0;
                break;
        }

        // Update the vehicle's position and direction
        timer++;
        if (timer == DELAY)
        {
            // Move forward, left, right, or back
            switch (direction)
            {
                case 0:
                    printf("Moving forward at %d km/h\n", speed);
                    break;
                case 90:
                    printf("Moving left at %d km/h\n", speed);
                    break;
                case 180:
                    printf("Moving back at %d km/h\n", speed);
                    break;
                case 270:
                    printf("Moving right at %d km/h\n", speed);
                    break;
            }

            timer = 0;
        }
    }

    return 0;
}