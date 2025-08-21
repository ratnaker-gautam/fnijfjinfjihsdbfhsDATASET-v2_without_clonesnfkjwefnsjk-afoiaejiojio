//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

typedef struct {
    double x;
    double y;
} point;

int main() {
    // Define the screen dimensions.
    int width = 800;
    int height = 600;

    // Allocate memory for the image.
    unsigned char *image = malloc(width * height * 3);

    // Initialize the image to black.
    for (int i = 0; i < width * height * 3; i++) {
        image[i] = 0;
    }

    // Generate the fractal.
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            // Convert the pixel coordinates to complex coordinates.
            double c_x = (x - width / 2) / (0.5 * width);
            double c_y = (height / 2 - y) / (0.5 * height);

            // Initialize the complex number.
            double complex c = c_x + c_y * I;

            // Iterate the complex number.
            int iterations = 0;
            while (cabs(c) < 2 && iterations < 255) {
                c = c * c + c_x + c_y * I;
                iterations++;
            }

            // Color the pixel.
            int color = 255 * iterations / 255;
            image[(y * width + x) * 3] = color;
            image[(y * width + x) * 3 + 1] = color;
            image[(y * width + x) * 3 + 2] = color;
        }
    }

    // Write the image to a file.
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);
    fwrite(image, 1, width * height * 3, fp);
    fclose(fp);

    // Free the memory allocated for the image.
    free(image);

    return 0;
}