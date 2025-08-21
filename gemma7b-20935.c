//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MOVE_FORWARD 0
#define MOVE_BACKWARD 1
#define MOVE_LEFT 2
#define MOVE_RIGHT 3

int main()
{
    srand(time(NULL));

    int direction = rand() % 4;
    int distance = rand() % 10 + 1;

    switch (direction)
    {
        case MOVE_FORWARD:
            for (int i = 0; i < distance; i++)
            {
                printf("Moving forward...\n");
                sleep(1);
            }
            break;
        case MOVE_BACKWARD:
            for (int i = 0; i < distance; i++)
            {
                printf("Moving backward...\n");
                sleep(1);
            }
            break;
        case MOVE_LEFT:
            for (int i = 0; i < distance; i++)
            {
                printf("Moving left...\n");
                sleep(1);
            }
            break;
        case MOVE_RIGHT:
            for (int i = 0; i < distance; i++)
            {
                printf("Moving right...\n");
                sleep(1);
            }
            break;
    }

    return 0;
}