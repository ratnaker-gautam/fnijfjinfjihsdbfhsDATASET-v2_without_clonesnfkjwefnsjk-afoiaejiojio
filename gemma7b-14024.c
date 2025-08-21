//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

void draw_rectangle(int x, int y, int w, int h);
void draw_circle(int x, int y, int r);
void draw_line(int x1, int y1, int x2, int y2);

int main()
{
    draw_rectangle(10, 10, 50, 20);
    draw_circle(20, 20, 10);
    draw_line(10, 30, 50, 30);

    return 0;
}

void draw_rectangle(int x, int y, int w, int h)
{
    for (int i = x; i < x + w; i++)
    {
        for (int j = y; j < y + h; j++)
        {
            printf("%c", '*');
        }

        printf("\n");
    }
}

void draw_circle(int x, int y, int r)
{
    for (int i = x - r; i <= x + r; i++)
    {
        for (int j = y - r; j <= y + r; j++)
        {
            int d = (i - x) * (i - x) + (j - y) * (j - y);

            if (d <= r * r)
            {
                printf("%c", '*');
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }
}

void draw_line(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;

    for (int i = 0; i <= dx; i++)
    {
        int y = y1 + (dy * i) / dx;

        draw_rectangle(x1 + i, y, 1, 1);
    }
}