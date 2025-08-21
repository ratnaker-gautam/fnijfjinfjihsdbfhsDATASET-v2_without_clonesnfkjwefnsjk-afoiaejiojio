//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 80

void draw_sky(int x, int y)
{
    int i, j;

    for (i = 0; i < MAX_WIDTH; i++)
    {
        for (j = 0; j < y; j++)
        {
            printf("%c ", rand() % 2 ? '*' : '.');
        }

        printf("\n");
    }
}

void draw_landscape(int x, int y)
{
    int i, j;

    for (i = 0; i < MAX_WIDTH; i++)
    {
        for (j = 0; j < y; j++)
        {
            printf("%c ", rand() % 3 ? '#' : '.');
        }

        printf("\n");
    }
}

void draw_buildings(int x, int y)
{
    int i, j;

    for (i = 0; i < MAX_WIDTH; i++)
    {
        for (j = 0; j < y; j++)
        {
            if (rand() % 5 == 0)
            {
                printf("%c ", rand() % 2 ? '#' : '.');
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main()
{
    draw_sky(10, 5);
    draw_landscape(10, 5);
    draw_buildings(10, 5);

    return 0;
}