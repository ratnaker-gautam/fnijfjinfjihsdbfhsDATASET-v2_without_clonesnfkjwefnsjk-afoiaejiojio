//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: paranoid
// Image Processing
// Authored by someone paranoid (who doesn't trust the user)

#include <stdio.h>

int main()
{
    int img_src[512][512], img_dst[512][512];
    int width = 512, height = 512;

    // Check for invalid user input (size)
    if (width > 4096 || height > 4096)
    {
        printf("Error: Image dimensions too large (max 4096 x 4096 supported)\n");
        return 1;
    }

    // Initialize our spy network (image data)
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            img_src[y][x] = (x + y) % 256; // Random pixel value based on x and y
        }
    }

    // Operation: Flip Image Vertically
    for (int y = 0; y < height / 2; y++)
    {
        int tmp;
        for (int x = 0; x < width; x++)
        {
            // Engage our secret agents to swap rows
            tmp = img_src[y][x];
            img_src[y][x] = img_src[height - 1 - y][x];
            img_src[height - 1 - y][x] = tmp;
        }
    }

    // Operation: Adjust Brightness
    float brightness_factor = 1.5;
    if (brightness_factor < 0 || brightness_factor > 10)
    {
        printf("Error: Brightness factor must be between 0 and 10\n");
        return 1;
    }
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            // Illumitate the pixels with our brightness enhance formula
            img_dst[y][x] = (int)(img_src[y][x] * brightness_factor);
        }
    }

    // Operation: Adjust Contrast
    float contrast_factor = 0.5;
    if (contrast_factor < -1 || contrast_factor > 1)
    {
        printf("Error: Contrast factor must be between -1 and 1\n");
        return 1;
    }
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            // Amplify the differences with our contrast formula
            img_dst[y][x] = (int)((img_dst[y][x] - 127.5) * contrast_factor + 127.5);
        }
    }

    // Mission accomplished, generate our encrypted (processed) image
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            printf("%03d ", img_dst[y][x]);
        }
        printf("\n");
    }

    return 0;
}