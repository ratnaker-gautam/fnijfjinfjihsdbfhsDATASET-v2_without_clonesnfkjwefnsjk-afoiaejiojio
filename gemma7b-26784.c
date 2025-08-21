//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

void draw_sky(int x, int y)
{
    int i, j;
    for (i = 0; i < x; i++)
    {
        for (j = 0; j < y; j++)
        {
            if (i >= 50 && j >= 20)
            {
                printf("#");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }
}

void draw_clouds(int x, int y)
{
    int i, j;
    for (i = 0; i < x; i++)
    {
        for (j = 0; j < y; j++)
        {
            if (i >= 20 && j >= 10)
            {
                printf("O");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }
}

void draw_mountains(int x, int y)
{
    int i, j;
    for (i = 0; i < x; i++)
    {
        for (j = 0; j < y; j++)
        {
            if (i >= 30 && j >= 0)
            {
                printf("|");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main()
{
    draw_sky(80, 20);
    draw_clouds(40, 10);
    draw_mountains(60, 15);

    return 0;
}