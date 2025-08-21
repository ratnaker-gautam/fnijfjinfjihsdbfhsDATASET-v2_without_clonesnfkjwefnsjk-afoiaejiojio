//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void draw_road(int x, int y)
{
    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < y; j++)
        {
            if (i == 0 || j == 0)
            {
                printf("=");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }
}

void draw_cars(int x, int y)
{
    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < y; j++)
        {
            if (i == 0 && j == 0)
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

int main()
{
    int x = 10;
    int y = 5;

    draw_road(x, y);
    draw_cars(x, y);

    return 0;
}