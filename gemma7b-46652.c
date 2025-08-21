//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACK 3

int main()
{
    int direction = FORWARD;
    int speed = 5;

    // Simulate robot movement
    for (int i = 0; i < 10; i++)
    {
        switch (direction)
        {
            case LEFT:
                printf("Robot is moving left\n");
                break;
            case RIGHT:
                printf("Robot is moving right\n");
                break;
            case FORWARD:
                printf("Robot is moving forward\n");
                break;
            case BACK:
                printf("Robot is moving back\n");
                break;
        }

        // Move forward
        for (int j = 0; j < speed; j++)
        {
            printf("Robot is moving forward\n");
        }

        // Turn right
        direction = RIGHT;

        // Move forward
        for (int j = 0; j < speed; j++)
        {
            printf("Robot is moving forward\n");
        }

        // Turn left
        direction = LEFT;
    }

    return 0;
}