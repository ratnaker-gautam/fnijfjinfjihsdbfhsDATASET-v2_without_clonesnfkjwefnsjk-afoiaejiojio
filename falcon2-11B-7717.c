//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define RIGHT 90
#define LEFT 270
#define UP 0
#define DOWN 180

// function to move robot in a square pattern
void moveRobot()
{
    int x = 0, y = 0;

    while (1)
    {
        printf("Current position: (%d, %d)\n", x, y);
        if (x == 0 && y == 0)
        {
            printf("End of movement\n");
            break;
        }

        switch (x)
        {
            case 0: 
                x = 0;
                y = (y + 1) % 4;
                break;

            case 1:
                x = 1;
                y = (y - 1) % 4;
                break;

            case 2:
                x = 2;
                y = (y + 1) % 4;
                break;

            case 3:
                x = 3;
                y = (y - 1) % 4;
                break;
        }

        // move robot
        switch (y)
        {
            case 0:
                printf("Moving right...\n");
                sleep(1);
                printf("Moving left...\n");
                sleep(1);
                break;

            case 1:
                printf("Moving up...\n");
                sleep(1);
                printf("Moving down...\n");
                sleep(1);
                break;

            case 2:
                printf("Moving left...\n");
                sleep(1);
                printf("Moving right...\n");
                sleep(1);
                break;

            case 3:
                printf("Moving down...\n");
                sleep(1);
                printf("Moving up...\n");
                sleep(1);
                break;
        }
    }
}

int main()
{
    moveRobot();
    return 0;
}