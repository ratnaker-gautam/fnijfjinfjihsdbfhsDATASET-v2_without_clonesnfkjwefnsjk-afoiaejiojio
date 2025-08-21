//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: accurate
#include <stdio.h>
#include <string.h>

int main()
{
    char image[1024];
    printf("Enter image data (separate pixels with spaces): ");
    fgets(image, 1024, stdin);

    int width = 0, height = 0;
    char *pixel = image;
    while (*pixel)
    {
        if (*pixel == ' ')
        {
            width++;
            pixel++;
        }
        height++;
        pixel++;
    }

    int pixels[height][width];
    pixel = image;
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            pixels[y][x] = *pixel;
            pixel++;
        }
    }

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            switch (pixels[y][x])
            {
                case '0':
                    printf(" ");
                    break;
                case '1':
                    printf("#");
                    break;
                default:
                    printf("%c", pixels[y][x]);
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}