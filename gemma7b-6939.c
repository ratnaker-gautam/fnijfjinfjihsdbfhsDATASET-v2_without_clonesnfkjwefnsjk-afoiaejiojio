//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 256

void itoa(int n, char *s)
{
    int i = 0;
    char tmp[11];

    if (n < 0)
    {
        s[0] = '-';
        n = -n;
    }

    while (n)
    {
        int digit = n % 10;
        tmp[i++] = digit + '0';
        n /= 10;
    }

    tmp[i] = '\0';
    strcpy(s, tmp);
}

void draw_ascii_art(int **img, int w, int h)
{
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            int pixel = img[y][x];

            switch (pixel)
            {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("=");
                    break;
                case 2:
                    printf("O");
                    break;
                case 3:
                    printf("X");
                    break;
                default:
                    printf("!");
            }
        }

        printf("\n");
    }
}

int main()
{
    int img[MAX_WIDTH][MAX_WIDTH] = {
        { 0, 1, 1, 0, 0 },
        { 1, 1, 1, 1, 0 },
        { 1, 0, 0, 1, 1 },
        { 0, 1, 1, 0, 0 },
        { 0, 0, 0, 0, 0 }
    };

    draw_ascii_art(img, 5, 5);

    return 0;
}