//Gemma-7B DATASET v1.0 Category: Image Editor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    // Declare variables
    int red, green, blue, pixel, x, y;
    char image[1000];

    // Open image file
    FILE *fp = fopen("image.jpg", "r");
    if (fp == NULL)
    {
        printf("Error opening image file.");
        return;
    }

    // Read image data
    fread(image, 1000, 1, fp);

    // Close image file
    fclose(fp);

    // Convert image data to pixels
    pixel = 0;
    for (x = 0; x < 1024; x++)
    {
        for (y = 0; y < 768; y++)
        {
            red = image[pixel] & 0xff;
            green = (image[pixel] & 0xff00) >> 8;
            blue = (image[pixel] & 0xff0000) >> 16;

            // Shock the pixel
            red = red * 2;
            green = green * 2;
            blue = blue * 2;

            // Write pixel data
            image[pixel] = (red & 0xff) | ((green & 0xff) << 8) | ((blue & 0xff) << 16);

            pixel++;
        }
    }

    // Save image file
    fp = fopen("shock.jpg", "w");
    if (fp == NULL)
    {
        printf("Error saving image file.");
        return;
    }

    fwrite(image, 1000, 1, fp);

    fclose(fp);

    printf("Image shocked successfully!");
}