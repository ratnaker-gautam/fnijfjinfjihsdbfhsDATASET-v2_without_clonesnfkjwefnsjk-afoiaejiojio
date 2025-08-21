//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char image[1024];
    int i, j, height, width;

    printf("Enter the image you want to convert: ");
    fgets(image, 1024, stdin);

    height = 0;
    for (i = 0; image[i] != '\0'; i++)
    {
        if (image[i] == '\n')
            height++;
    }

    width = 0;
    for (j = 0; image[j] != '\0'; j++)
    {
        if (image[j] != '\n')
            width++;
    }

    printf("The image dimensions are: %d x %d\n", width, height);

    for (i = 0; image[i] != '\0'; i++)
    {
        switch (image[i])
        {
            case '.':
                printf(" ");
                break;
            case '-':
                printf("=");
                break;
            case '#':
                printf("#");
                break;
            default:
                printf(" ");
                break;
        }
    }

    printf("\n");

    return 0;
}