//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int ch, x, y, z;
    char cmd;

    printf("Enter 'A' to control the blue car, 'B' to control the red car, or 'C' to control the green car: ");
    scanf(" %c", &cmd);

    switch (cmd)
    {
        case 'A':
            printf("Enter the direction (N, S, E, W): ");
            scanf(" %s", &ch);
            switch (ch)
            {
                case 'N':
                    x = 1;
                    y = 0;
                    z = 0;
                    break;
                case 'S':
                    x = -1;
                    y = 0;
                    z = 0;
                    break;
                case 'E':
                    x = 0;
                    y = 1;
                    z = 0;
                    break;
                case 'W':
                    x = 0;
                    y = -1;
                    z = 0;
                    break;
            }
            printf("The blue car is moving in the %d %d %d direction.\n", x, y, z);
            break;

        case 'B':
            printf("Enter the direction (N, S, E, W): ");
            scanf(" %s", &ch);
            switch (ch)
            {
                case 'N':
                    x = 1;
                    y = 0;
                    z = 0;
                    break;
                case 'S':
                    x = -1;
                    y = 0;
                    z = 0;
                    break;
                case 'E':
                    x = 0;
                    y = 1;
                    z = 0;
                    break;
                case 'W':
                    x = 0;
                    y = -1;
                    z = 0;
                    break;
            }
            printf("The red car is moving in the %d %d %d direction.\n", x, y, z);
            break;

        case 'C':
            printf("Enter the direction (N, S, E, W): ");
            scanf(" %s", &ch);
            switch (ch)
            {
                case 'N':
                    x = 1;
                    y = 0;
                    z = 0;
                    break;
                case 'S':
                    x = -1;
                    y = 0;
                    z = 0;
                    break;
                case 'E':
                    x = 0;
                    y = 1;
                    z = 0;
                    break;
                case 'W':
                    x = 0;
                    y = -1;
                    z = 0;
                    break;
            }
            printf("The green car is moving in the %d %d %d direction.\n", x, y, z);
            break;
    }

    return 0;
}