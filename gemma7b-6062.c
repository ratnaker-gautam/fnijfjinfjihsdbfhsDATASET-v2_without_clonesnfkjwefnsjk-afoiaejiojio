//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

void itoa(int num, char *str)
{
    int i = 0;
    char n[10];

    if (num < 0) {
        str[0] = '-';
        num = -num;
    } else {
        str[0] = '+';
    }

    do {
        n[i++] = num % 10 + '0';
        num /= 10;
    } while (num);

    n[i] = '\0';
    strcpy(str, n);
}

int main()
{
    int image_width = 20;
    int image_height = 10;
    char image[image_width * image_height];

    // Create a sample image
    for (int y = 0; y < image_height; y++)
    {
        for (int x = 0; x < image_width; x++)
        {
            image[x + image_width * y] = (x == y) ? 255 : 0;
        }
    }

    // Convert the image to ASCII art
    for (int y = 0; y < image_height; y++)
    {
        for (int x = 0; x < image_width; x++)
        {
            itoa(image[x + image_width * y], image);
            printf("%s ", image);
        }
        printf("\n");
    }

    return 0;
}