//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACKWARD 3

int main()
{
    int direction = FORWARD;
    int speed = 5;
    int i = 0;

    while (1)
    {
        switch (direction)
        {
            case LEFT:
                printf("C-Robot is moving left!\n");
                i++;
                if (i == speed)
                {
                    direction = RIGHT;
                    i = 0;
                }
                break;
            case RIGHT:
                printf("C-Robot is moving right!\n");
                i++;
                if (i == speed)
                {
                    direction = FORWARD;
                    i = 0;
                }
                break;
            case FORWARD:
                printf("C-Robot is moving forward!\n");
                i++;
                if (i == speed)
                {
                    direction = BACKWARD;
                    i = 0;
                }
                break;
            case BACKWARD:
                printf("C-Robot is moving backward!\n");
                i++;
                if (i == speed)
                {
                    direction = LEFT;
                    i = 0;
                }
                break;
        }

        sleep(1);
    }

    return 0;
}