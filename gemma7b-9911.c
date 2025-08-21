//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char img[1024];
    char ascii[1024];
    int w, h;

    // Get image and dimensions
    printf("Enter image: ");
    scanf("%s", img);
    printf("Enter width: ");
    scanf("%d", &w);
    printf("Enter height: ");
    scanf("%d", &h);

    // Convert image to ASCII art
    convertImage(img, ascii, w, h);

    // Print ASCII art
    printf("ASCII art:\n");
    printf("%s", ascii);

    return 0;
}

void convertImage(char *img, char *ascii, int w, int h)
{
    int i, j, r, g, b;
    char pixel;

    for (i = 0; i < h; i++)
    {
        for (j = 0; j < w; j++)
        {
            pixel = img[i * w + j];

            // Convert pixel color to ASCII character
            switch (pixel)
            {
                case 0:
                    ascii[i * w + j] = ' ';
                    break;
                case 255:
                    ascii[i * w + j] = '*';
                    break;
                default:
                    ascii[i * w + j] = pixel / 2 + 32;
            }
        }
    }
}