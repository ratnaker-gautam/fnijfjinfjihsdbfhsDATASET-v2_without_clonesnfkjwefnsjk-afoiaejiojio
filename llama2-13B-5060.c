//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH  800
#define HEIGHT 600

void draw_pattern(void);
void draw_line(int x1, int y1, int x2, int y2);

int main(void)
{
    srand(time(NULL));

    draw_pattern();

    return 0;
}

void draw_pattern(void)
{
    int x, y, i, j;
    char color;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            color = rand() % 2 ? 'X' : 'O';
            draw_line(x, y, x + 1, y);
            draw_line(x, y, x - 1, y);
            draw_line(x, y + 1, x, y + 2);
            draw_line(x, y + 1, x + 1, y + 2);
            putchar(color);
        }
    }
}

void draw_line(int x1, int y1, int x2, int y2)
{
    int x, y;

    for (x = x1; x <= x2; x++) {
        putchar(('#' + (x - x1) % 2));
    }

    for (y = y1; y <= y2; y++) {
        putchar((x - x1) / 2 + '0');
    }

    putchar('\n');
}