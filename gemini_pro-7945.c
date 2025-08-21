//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    // Create an image buffer
    unsigned char *image = malloc(WIDTH * HEIGHT * 3);

    // Initialize the image buffer to black
    for (int i = 0; i < WIDTH * HEIGHT * 3; i++) {
        image[i] = 0;
    }

    // Iterate over each pixel in the image
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            // Convert the pixel coordinates to complex coordinates
            double cx = 4.0 * (x - WIDTH / 2) / WIDTH;
            double cy = 4.0 * (y - HEIGHT / 2) / HEIGHT;

            // Initialize the complex number z
            double complex z = cx + cy * I;

            // Iterate the complex number z
            int iterations = 0;
            while (cabs(z) < 2.0 && iterations < 1000) {
                z = z * z + cx + cy * I;
                iterations++;
            }

            // Color the pixel based on the number of iterations
            if (iterations == 1000) {
                image[3 * (x + y * WIDTH)] = 0;
                image[3 * (x + y * WIDTH) + 1] = 0;
                image[3 * (x + y * WIDTH) + 2] = 0;
            } else {
                image[3 * (x + y * WIDTH)] = 255 * iterations / 1000;
                image[3 * (x + y * WIDTH) + 1] = 255 * iterations / 1000;
                image[3 * (x + y * WIDTH) + 2] = 255 * iterations / 1000;
            }
        }
    }

    // Write the image buffer to a file
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    // Free the image buffer
    free(image);

    return 0;
}