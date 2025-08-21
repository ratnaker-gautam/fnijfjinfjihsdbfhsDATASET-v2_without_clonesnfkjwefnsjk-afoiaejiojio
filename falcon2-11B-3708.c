//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void)
{
    int width = 800;
    int height = 600;
    int i, j, max_iter = 255;
    unsigned char *pixels;

    printf("Generating Mandelbrot set...\n");

    // Allocate memory for the image
    pixels = (unsigned char *)malloc(width * height * sizeof(unsigned char));
    if (pixels == NULL) {
        printf("Error allocating memory\n");
        return 1;
    }

    // Initialize the image with black
    for (i = 0; i < width * height; i++) {
        pixels[i] = 0;
    }

    // Iterate over each pixel
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            // Calculate the current pixel's color
            int cx = i - width / 2;
            int cy = j - height / 2;
            double x = cx * 2.0 / width - 1.0;
            double y = cy * 2.0 / height - 1.0;
            double z = 0;
            int count = 0;

            for (int k = 0; k < max_iter; k++) {
                z = z * z + x;
                if (z * z + y >= 4) {
                    break;
                }
            }

            pixels[i * width + j] = count % 255;
        }
    }

    // Output the image to a file
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        free(pixels);
        return 1;
    }

    fwrite("P6\n", 1, 3, fp);
    fwrite("255\n", 1, 3, fp);
    fwrite("255\n", 1, 3, fp);
    fwrite("%d %d\n", width, height, fp);
    fwrite("0\n", 1, 3, fp);
    fwrite("0\n", 1, 3, fp);
    fwrite("0\n", 1, 3, fp);

    fwrite("255\n", 1, 3, fp);
    fwrite("0\n", 1, 3, fp);
    fwrite("0\n", 1, 3, fp);
    fwrite("0\n", 1, 3, fp);

    fwrite(pixels, width * height, 1, fp);
    fclose(fp);

    printf("Mandelbrot set saved to mandelbrot.ppm\n");

    // Free the memory
    free(pixels);

    return 0;
}