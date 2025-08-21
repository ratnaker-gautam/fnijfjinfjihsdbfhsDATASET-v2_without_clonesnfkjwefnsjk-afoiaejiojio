//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACK 3

int main()
{
    int direction = 0;
    int i = 0;

    while (1)
    {
        switch (direction)
        {
            case LEFT:
                printf("Turning left...\n");
                direction = BACK;
                break;
            case RIGHT:
                printf("Turning right...\n");
                direction = FORWARD;
                break;
            case FORWARD:
                printf("Moving forward...\n");
                i++;
                if (i >= 10)
                {
                    direction = LEFT;
                }
                break;
            case BACK:
                printf("Moving back...\n");
                i--;
                if (i <= 0)
                {
                    direction = RIGHT;
                }
                break;
        }

        printf("Current position: (%d, %d)\n", i, direction);

        sleep(1);
    }

    return 0;
}