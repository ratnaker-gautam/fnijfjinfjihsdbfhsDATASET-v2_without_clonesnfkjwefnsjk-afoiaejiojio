//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: brave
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

    // Define the fractal parameters
    double cx = -0.7;
    double cy = 0.27015;
    double zoom = 1.0;
    int max_iterations = 256;

    // Iterate over each pixel in the image buffer
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to complex coordinates
            double zx = 1.5 * (x - WIDTH / 2) / (0.5 * zoom * WIDTH);
            double zy = 1.0 * (y - HEIGHT / 2) / (0.5 * zoom * HEIGHT);

            // Iterate the pixel through the Mandelbrot set
            int iteration = 0;
            double zx_temp;
            while (zx * zx + zy * zy < 4 && iteration < max_iterations) {
                zx_temp = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = zx_temp;
                iteration++;
            }

            // Color the pixel based on the number of iterations
            int color = 255 * iteration / max_iterations;
            image[3 * (y * WIDTH + x) + 0] = color;
            image[3 * (y * WIDTH + x) + 1] = color;
            image[3 * (y * WIDTH + x) + 2] = color;
        }
    }

    // Write the image buffer to a file
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    // Free the image buffer
    free(image);

    return 0;
}