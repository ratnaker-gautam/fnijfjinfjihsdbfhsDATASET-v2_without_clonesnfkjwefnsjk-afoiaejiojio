//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void findMidpoint(int x1, int y1, int x2, int y2)
{
    int xMidpoint = (x1 + x2) / 2;
    int yMidpoint = (y1 + y2) / 2;

    printf("Midpoint: (%d, %d)\n", xMidpoint, yMidpoint);
}

void drawLine(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    if (dx > dy)
    {
        // Draw horizontal line
        for (int i = x1; i <= x2; i++)
        {
            for (int j = y1; j <= y2; j++)
            {
                printf("%c", '*');
            }
            printf("\n");
        }
    }
    else
    {
        // Draw vertical line
        for (int i = y1; i <= y2; i++)
        {
            for (int j = x1; j <= x2; j++)
            {
                printf("%c", '*');
            }
            printf("\n");
        }
    }
}

int main()
{
    findMidpoint(10, 20, 30, 40);
    drawLine(20, 30, 40, 30);

    return 0;
}