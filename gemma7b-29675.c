//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char image_to_ascii(unsigned char pixel)
{
    switch (pixel)
    {
        case 0:
            return ' ';
        case 1:
            return '.';
        case 2:
            return '_';
        case 3:
            return 'o';
        case 4:
            return '=';
        case 5:
            return '|';
        case 6:
            return '+';
        case 7:
            return '*';
        case 8:
            return '#';
        default:
            return '?';
    }
}

int main()
{
    unsigned char image_data[] = {
        0, 1, 1, 0,
        1, 1, 1, 1,
        1, 0, 1, 1,
        0, 0, 0, 0
    };

    int image_width = 4;
    int image_height = 4;

    for (int y = 0; y < image_height; y++)
    {
        for (int x = 0; x < image_width; x++)
        {
            unsigned char pixel = image_data[y * image_width + x];
            char ascii_pixel = image_to_ascii(pixel);
            printf("%c ", ascii_pixel);
        }
        printf("\n");
    }

    return 0;
}