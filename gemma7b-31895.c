//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int i = 0;

    while (1)
    {
        // Dance moves
        switch (i)
        {
            case 0:
                printf("C-Robot is doing the Macarena!\n");
                break;
            case 1:
                printf("C-Robot is bustin' a move!\n");
                break;
            case 2:
                printf("C-Robot is doing the Robot Dance!\n");
                break;
            case 3:
                printf("C-Robot is showing off its moves!\n");
                break;
            default:
                printf("C-Robot is taking a break.\n");
                i = 0;
                break;
        }

        // Spin around
        for (int j = 0; j < 10; j++)
        {
            printf("C-Robot is spinning!\n");
            sleep(1);
        }

        // Move forward
        for (int j = 0; j < 5; j++)
        {
            printf("C-Robot is moving forward!\n");
            sleep(1);
        }

        // Turn right
        for (int j = 0; j < 5; j++)
        {
            printf("C-Robot is turning right!\n");
            sleep(1);
        }

        i++;
    }
}