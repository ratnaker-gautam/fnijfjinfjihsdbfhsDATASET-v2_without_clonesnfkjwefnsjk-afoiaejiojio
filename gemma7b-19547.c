//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    int x = 0, y = 0, z = 0, r = 0, b = 0, t = 0, a = 0;
    char ch, direction;
    time_t start_time, end_time;

    start_time = time(NULL);

    while (1)
    {
        printf("Enter direction (N, S, E, W): ");
        scanf(" %c", &direction);

        switch (direction)
        {
            case 'N':
                y++;
                break;
            case 'S':
                y--;
                break;
            case 'E':
                x++;
                break;
            case 'W':
                x--;
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        printf("Enter speed (1-10): ");
        scanf(" %d", &t);

        for (int i = 0; i < t; i++)
        {
            printf("Vehicle moving...\n");
            sleep(1);
        }

        end_time = time(NULL);
        r = end_time - start_time;
        b = x + y + z;

        printf("Time taken: %d seconds\n", r);
        printf("Total distance traveled: %d units\n", b);

        if (b >= 100)
        {
            printf("Congratulations! You have reached the goal.\n");
            break;
        }

        printf("Continue? (Y/N): ");
        scanf(" %c", &ch);

        if (ch == 'N')
        {
            break;
        }
    }

    return 0;
}