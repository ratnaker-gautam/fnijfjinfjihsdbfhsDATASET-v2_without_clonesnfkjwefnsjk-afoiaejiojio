//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80

int main()
{
    char image[] = " _____________________\n"
                       "/|\\__/|/\n"
                       "| \__) |/\n"
                       " \__) \__)\n"
                       " \__) \__)\n"
                       "_____________________";

    int width = 0;
    int height = 0;

    for (int y = 0; image[y] != '\0'; y++)
    {
        for (int x = 0; image[x] != '\0'; x++)
        {
            if (image[x] != ' ')
            {
                width++;
            }
        }
        height++;
    }

    int pixels[height][width];

    for (int y = 0; image[y] != '\0'; y++)
    {
        for (int x = 0; image[x] != '\0'; x++)
        {
            if (image[x] == ' ')
            {
                pixels[y][x] = 0;
            }
            else
            {
                pixels[y][x] = 1;
            }
        }
    }

    for (int y = 0; pixels[y][0] != '\0'; y++)
    {
        for (int x = 0; pixels[y][x] != '\0'; x++)
        {
            if (pixels[y][x] == 1)
            {
                printf("%c", '_');
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}