//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 255

void draw_pixel(int x, int y)
{
    printf("%c ", x + 1, y + 1);
    printf("%c ", MAX);
}

void draw_square(int x, int y, int size)
{
    for (int i = x; i < x + size; i++)
    {
        for (int j = y; j < y + size; j++)
        {
            draw_pixel(i, j);
        }
    }
}

int main()
{
    char *data = "HELLO WORLD!";
    int w = 10, h = 10;

    draw_square(0, 0, w);
    draw_square(0, h, w);

    int d = 0;
    for (int i = 0; data[i] != '\0'; i++)
    {
        switch (data[i])
        {
            case 'A':
            case 'B':
            case 'C':
            case 'D':
            case 'E':
            case 'F':
            case 'G':
            case 'H':
            case 'I':
            case 'J':
                draw_square(d, 0, 1);
                d++;
                break;
            case 'K':
            case 'L':
            case 'M':
            case 'N':
            case 'O':
            case 'P':
            case 'Q':
            case 'R':
            case 'S':
            case 'T':
            case 'U':
            case 'V':
            case 'W':
            case 'X':
            case 'Y':
            case 'Z':
                draw_square(d, h, 1);
                d++;
                break;
            default:
                draw_square(d, h, 1);
                d++;
                break;
        }
    }

    draw_square(w, h, w);

    return 0;
}