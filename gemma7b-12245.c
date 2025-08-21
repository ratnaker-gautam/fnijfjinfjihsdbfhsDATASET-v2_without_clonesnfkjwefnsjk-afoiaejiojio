//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACK 3

int main()
{
    int direction = BACK;
    int speed = 5;
    char key;

    while (1)
    {
        switch (direction)
        {
            case LEFT:
                printf("C-Robot moving left...\n");
                break;
            case RIGHT:
                printf("C-Robot moving right...\n");
                break;
            case FORWARD:
                printf("C-Robot moving forward...\n");
                break;
            case BACK:
                printf("C-Robot moving back...\n");
                break;
        }

        printf("Press any key to continue...");
        key = getchar();

        switch (key)
        {
            case 'a':
                direction = LEFT;
                break;
            case 'd':
                direction = RIGHT;
                break;
            case 'w':
                direction = FORWARD;
                break;
            case 's':
                direction = BACK;
                break;
            case 'q':
                exit(0);
                break;
        }

        sleep(speed);
    }
}