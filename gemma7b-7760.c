//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char image[1024] = "";
    printf("Enter image data (separate pixels with spaces): ");
    fgets(image, 1024, stdin);

    int width = 0;
    int height = 0;
    char pixel = ' ';
    int i = 0;

    // Analyze image data to determine dimensions and pixel value
    while (image[i] != '\0')
    {
        if (image[i] == ' ' && width == 0)
        {
            width++;
        }
        else if (image[i] == ' ' && height == 0)
        {
            height++;
        }
        else if (image[i] >= 'a' && image[i] <= 'z')
        {
            pixel = image[i];
        }
        i++;
    }

    // Create ASCII art
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            switch (pixel)
            {
                case 'a':
                    printf(" ");
                    break;
                case 'b':
                    printf("!");
                    break;
                case 'c':
                    printf("$");
                    break;
                case 'd':
                    printf("%");
                    break;
                case 'e':
                    printf("=");
                    break;
                default:
                    printf(" ");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}