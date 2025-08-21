//Gemma-7B DATASET v1.0 Category: Pattern printing ; Style: immersive
// A cosmic dance of stars, swirling galaxies, and celestial rivers

#include <stdio.h>

int main()
{

    // Stars
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            if (j % 2 == 0)
            {
                printf("* ");
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }

    // Galaxies
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            if (j % 4 == 0)
            {
                printf("G ");
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }

    // Celestial Rivers
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            if (j % 3 == 0)
            {
                printf("R ");
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }

    return 0;
}