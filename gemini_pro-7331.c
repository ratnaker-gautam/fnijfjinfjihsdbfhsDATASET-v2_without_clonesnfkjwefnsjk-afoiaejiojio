//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

unsigned char image[WIDTH * HEIGHT * 3];

int main()
{
    // Create a file to store the image.
    FILE *f = fopen("image.ppm", "wb");
    if (f == NULL)
    {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Write the header of the PPM file.
    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    // Generate the image data.
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            // Get the pixel value.
            double r = ((double)x / (double)WIDTH) * 255.0;
            double g = ((double)y / (double)HEIGHT) * 255.0;
            double b = 255.0 - (r + g);

            // Add noise to the pixel value.
            r += (double)rand() / (double)RAND_MAX * 25.0;
            g += (double)rand() / (double)RAND_MAX * 25.0;
            b += (double)rand() / (double)RAND_MAX * 25.0;

            // Clamp the pixel value to the range [0, 255].
            r = fmin(fmax(r, 0.0), 255.0);
            g = fmin(fmax(g, 0.0), 255.0);
            b = fmin(fmax(b, 0.0), 255.0);

            // Write the pixel value to the file.
            fputc((int)r, f);
            fputc((int)g, f);
            fputc((int)b, f);
        }
    }

    // Close the file.
    fclose(f);

    return EXIT_SUCCESS;
}