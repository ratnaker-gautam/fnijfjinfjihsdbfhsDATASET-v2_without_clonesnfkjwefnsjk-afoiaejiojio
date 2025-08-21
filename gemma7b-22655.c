//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int direction = 0;
    int speed = 5;
    char key;

    while (1)
    {
        printf("Press a key: ");
        key = getchar();

        switch (key)
        {
            case 'w':
                direction = 1;
                break;
            case 'a':
                direction = 2;
                break;
            case 's':
                direction = 3;
                break;
            case 'd':
                direction = 4;
                break;
            default:
                printf("Invalid key.\n");
                break;
        }

        switch (direction)
        {
            case 1:
                printf("C robot is moving forward at speed %d.\n", speed);
                break;
            case 2:
                printf("C robot is moving left at speed %d.\n", speed);
                break;
            case 3:
                printf("C robot is moving back at speed %d.\n", speed);
                break;
            case 4:
                printf("C robot is moving right at speed %d.\n", speed);
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        sleep(1);
    }

    return 0;
}