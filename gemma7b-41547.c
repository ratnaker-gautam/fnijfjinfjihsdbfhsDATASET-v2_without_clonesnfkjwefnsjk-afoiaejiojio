//Gemma-7B DATASET v1.0 Category: Educational ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");

    // Draw a spiral
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (i == j)
            {
                printf("%c", 248);
            }
            else
            {
                printf("%c", 32);
            }
        }
        printf("\n");
    }

    // Draw a flower
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (i == 0 && j >= 1 && j <= 3)
            {
                printf("%c", 248);
            }
            else if (i == 1 && j >= 0 && j <= 2)
            {
                printf("%c", 248);
            }
            else if (i == 2 && j >= 0 && j <= 2)
            {
                printf("%c", 248);
            }
            else
            {
                printf("%c", 32);
            }
        }
        printf("\n");
    }

    return 0;
}