//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void draw_sky(int x, int y)
{
    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < y; j++)
        {
            printf("%c ", 248);
        }
        printf("\n");
    }
}

void draw_ground(int x, int y)
{
    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < y; j++)
        {
            printf("%c ", 160);
        }
        printf("\n");
    }
}

void draw_buildings(int x, int y)
{
    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < y; j++)
        {
            if (i % 2 == 0)
            {
                printf("%c ", 173);
            }
            else
            {
                printf("%c ", 162);
            }
        }
        printf("\n");
    }
}

int main()
{
    draw_sky(50, 20);
    draw_ground(50, 20);
    draw_buildings(10, 10);

    return 0;
}