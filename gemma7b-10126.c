//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STARS 100

void main()
{
    int x, y, z;
    time_t t;
    srand(time(NULL));

    // Create a starry sky
    for (x = 0; x < STARS; x++)
    {
        int r = rand() % 256;
        int g = rand() % 256;
        int b = rand() % 256;
        printf("\033[38;2;rgb;%d, %d, %d]o", r, g, b);
    }

    // Travel through space
    printf("\n\033[H\033[J");
    for (z = 0; z < 5; z++)
    {
        for (y = 0; y < 5; y++)
        {
            for (x = 0; x < 5; x++)
            {
                int n = rand() % 3;
                switch (n)
                {
                    case 0:
                        printf(" ");
                        break;
                    case 1:
                        printf(".");
                        break;
                    case 2:
                        printf("*");
                        break;
                }
            }
            printf("\n");
        }
        printf("\n");
    }

    // Land on a comet
    printf("\033[H\033[J");
    for (y = 0; y < 5; y++)
    {
        for (x = 0; x < 5; x++)
        {
            if (x == rand() % 5 && y == rand() % 5)
            {
                printf("X");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}