//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Variables for image data and ASCII art conversion
    char image[1024];
    int width, height;
    char asciiArt[1024];

    // Get image data from the user
    printf("Enter the image data (separated by commas): ");
    scanf("%s", image);

    // Convert image data to ASCII art
    convertImageToASCIIArt(image, &width, &height, asciiArt);

    // Print the ASCII art
    printf("Your ASCII art:\n\n");
    printf("%s", asciiArt);

    return 0;
}

void convertImageToASCIIArt(char *image, int *width, int *height, char *asciiArt)
{
    // Calculate the image width and height
    *width = countPixels(image);
    *height = imageHeight(image);

    // Allocate memory for the ASCII art
    asciiArt = malloc((*width) * (*height) * sizeof(char));

    // Convert the image pixels to ASCII art characters
    convertPixelsToASCIIArt(image, asciiArt);

    // Return the ASCII art
    return;
}

int countPixels(char *image)
{
    // Count the number of pixels in the image
    int pixels = 0;
    char *p = image;
    while (*p)
    {
        if (*p != ',')
            pixels++;
        p++;
    }
    return pixels;
}

int imageHeight(char *image)
{
    // Calculate the image height by counting the number of lines in the image data
    int height = 1;
    char *p = image;
    while (*p)
    {
        if (*p == '\n')
            height++;
        p++;
    }
    return height;
}

void convertPixelsToASCIIArt(char *image, char *asciiArt)
{
    // Convert each pixel to an ASCII character
    char *pImage = image;
    char *pASCII = asciiArt;
    while (*pImage)
    {
        int pixelValue = *pImage;
        switch (pixelValue)
        {
            case 0:
                *pASCII = ' ';
                break;
            case 1:
                *pASCII = '.';
                break;
            case 2:
                *pASCII = '+';
                break;
            case 3:
                *pASCII = '*';
                break;
            default:
                *pASCII = '#';
                break;
        }
        pASCII++;
        pImage++;
    }
}