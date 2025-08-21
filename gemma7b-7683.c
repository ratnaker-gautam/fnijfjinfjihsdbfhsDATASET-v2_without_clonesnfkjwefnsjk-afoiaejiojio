//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char image[] = "R&J.bmp";
    FILE *fp;
    unsigned char pixel;
    int x, y;

    fp = fopen(image, "rb");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        exit(1);
    }

    x = 0;
    y = 0;
    while (fread(&pixel, 1, 1, fp) == 1)
    {
        switch (pixel)
        {
            case 0:
                printf(" ");
                break;
            case 1:
                printf(".");
                break;
            case 2:
                printf("o");
                break;
            case 3:
                printf("*");
                break;
            case 4:
                printf("#");
                break;
            default:
                printf("!");
                break;
        }

        x++;
        if (x == 20)
        {
            printf("\n");
            x = 0;
            y++;
        }
    }

    fclose(fp);

    return 0;
}