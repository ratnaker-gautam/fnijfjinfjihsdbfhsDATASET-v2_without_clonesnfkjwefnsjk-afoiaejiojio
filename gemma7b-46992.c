//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACK 3

int main()
{
    int direction = 0;
    int speed = 0;
    int timer = 0;

    while (1)
    {
        char command = getchar();

        switch (command)
        {
            case 'w':
                speed = 10;
                direction = FORWARD;
                break;
            case 'a':
                speed = 5;
                direction = LEFT;
                break;
            case 's':
                speed = 10;
                direction = BACK;
                break;
            case 'd':
                speed = 5;
                direction = RIGHT;
                break;
            case 'q':
                speed = 0;
                direction = 0;
                break;
        }

        timer = 0;

        while (timer < speed)
        {
            switch (direction)
            {
                case FORWARD:
                    printf("Moving forward...\n");
                    break;
                case LEFT:
                    printf("Moving left...\n");
                    break;
                case BACK:
                    printf("Moving back...\n");
                    break;
                case RIGHT:
                    printf("Moving right...\n");
                    break;
            }

            timer++;
            sleep(0.1);
        }

        printf("Stopped.\n");
    }

    return 0;
}