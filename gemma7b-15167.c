//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACK 3

int main()
{
    int direction = RIGHT;
    int speed = 5;
    int x = 0, y = 0;

    for (int i = 0; i < 100; i++)
    {
        switch (direction)
        {
            case LEFT:
                x--;
                break;
            case RIGHT:
                x++;
                break;
            case FORWARD:
                y++;
                break;
            case BACK:
                y--;
                break;
        }

        printf("C-Robot position: (%d, %d)\n", x, y);

        // Randomly change direction
        int rand_dir = rand() % 4;
        switch (rand_dir)
        {
            case 0:
                direction = LEFT;
                break;
            case 1:
                direction = RIGHT;
                break;
            case 2:
                direction = FORWARD;
                break;
            case 3:
                direction = BACK;
                break;
        }

        sleep(speed);
    }

    return 0;
}