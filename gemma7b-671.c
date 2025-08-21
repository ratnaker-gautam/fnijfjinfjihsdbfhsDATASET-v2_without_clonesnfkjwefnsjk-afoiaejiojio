//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

void convert_image_to_ascii(FILE *fp)
{
    unsigned char pixel;
    int i, j;

    fp = fopen("image.bmp", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    for (i = 0; i < 256; i++)
    {
        for (j = 0; j < 256; j++)
        {
            pixel = fgetc(fp);
            switch (pixel)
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
                default:
                    printf("Error");
            }
        }
        printf("\n");
    }

    fclose(fp);
}

int main()
{
    convert_image_to_ascii(NULL);

    return 0;
}