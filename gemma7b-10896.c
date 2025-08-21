//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

void image_to_ascii(unsigned char *image, int width, int height)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int pixel_value = image[y * width + x];
            switch (pixel_value)
            {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf(". ");
                    break;
                case 2:
                    printf(".. ");
                    break;
                case 3:
                    printf("... ");
                    break;
                case 4:
                    printf(".... ");
                    break;
                case 5:
                    printf("..... ");
                    break;
                default:
                    printf("Error!");
                    break;
            }
        }
        printf("\n");
    }
}

int main()
{
    unsigned char image[] = {
        0, 1, 1, 0, 0,
        1, 1, 1, 1, 0,
        1, 1, 0, 1, 1,
        0, 1, 1, 0, 0,
        0, 0, 0, 0, 0
    };

    image_to_ascii(image, 5, 5);

    return 0;
}