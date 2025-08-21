//Falcon2-11B DATASET v1.0 Category: Image Steganography ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BPP 3
#define WIDTH 500
#define HEIGHT 500
#define SIZEOF(T) (sizeof(T) / (char)0)

typedef struct
{
    int red;
    int green;
    int blue;
} pixel;

int main()
{
    unsigned char secret[10]; // Secret message to hide
    unsigned char *image = malloc(WIDTH * HEIGHT * BPP * SIZEOF(pixel)); // Allocate memory for image
    unsigned char *secret_image = malloc(10 * SIZEOF(pixel)); // Allocate memory for secret image
    pixel *pixels = (pixel*)image; // Pointer to pixels array
    pixel *secret_pixels = (pixel*)secret_image; // Pointer to secret pixels array

    // Initialize image pixels
    for (int i = 0; i < WIDTH * HEIGHT * BPP; i++)
    {
        pixels[i].red = (rand() % 256) / (float)255;
        pixels[i].green = (rand() % 256) / (float)255;
        pixels[i].blue = (rand() % 256) / (float)255;
    }

    // Initialize secret pixels
    for (int i = 0; i < 10; i++)
    {
        secret_pixels[i].red = (rand() % 256) / (float)255;
        secret_pixels[i].green = (rand() % 256) / (float)255;
        secret_pixels[i].blue = (rand() % 256) / (float)255;
    }

    // Modify image pixels to hide secret
    for (int i = 0; i < WIDTH * HEIGHT * BPP; i++)
    {
        pixels[i].red += secret_pixels[i].red / (float)10;
        pixels[i].green += secret_pixels[i].green / (float)10;
        pixels[i].blue += secret_pixels[i].blue / (float)10;
    }

    // Save modified image
    FILE* fp = fopen("output.bmp", "wb"); // Output file name
    fwrite(image, WIDTH * HEIGHT * BPP * SIZEOF(pixel), 1, fp); // Write modified image to file
    fclose(fp);

    free(image); // Free allocated memory for image
    free(secret_image); // Free allocated memory for secret image

    return 0;
}