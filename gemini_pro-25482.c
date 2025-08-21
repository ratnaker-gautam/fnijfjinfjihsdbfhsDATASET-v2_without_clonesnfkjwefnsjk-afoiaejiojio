//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    // Initialize the image data.
    unsigned char image[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x] = 0;
        }
    }

    // Define the fractal parameters.
    double cx = -0.7;
    double cy = 0.27015;
    double zoom = 1.0;
    int max_iterations = 100;

    // Iterate over each pixel in the image.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to complex coordinates.
            double zx = (x - WIDTH / 2) / (0.5 * zoom * WIDTH);
            double zy = (y - HEIGHT / 2) / (0.5 * zoom * HEIGHT);

            // Iterate the pixel using the Mandelbrot set formula.
            int iteration = 0;
            while (zx * zx + zy * zy <= 4 && iteration < max_iterations) {
                double tmp = zx * zx - zy * zy + cx;
                zy = 2 * zx * zy + cy;
                zx = tmp;
                iteration++;
            }

            // Set the pixel color based on the number of iterations.
            if (iteration == max_iterations) {
                image[y][x] = 0;
            } else {
                image[y][x] = 255 * iteration / max_iterations;
            }
        }
    }

    // Write the image to a PPM file.
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, sizeof(image), 1, fp);
    fclose(fp);

    return 0;
}