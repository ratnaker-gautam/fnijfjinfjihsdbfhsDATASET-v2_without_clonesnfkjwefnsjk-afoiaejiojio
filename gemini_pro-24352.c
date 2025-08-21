//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: mathematical
#include <stdio.h>
#include <complex.h>
#include <stdlib.h>

#define WIDTH 1024
#define HEIGHT 1024
#define MAX_ITER 1000
#define X_MIN -2.0
#define X_MAX 2.0
#define Y_MIN -2.0
#define Y_MAX 2.0

int main() {
    // Create a bitmap file header
    FILE *fp = fopen("fractal.bmp", "wb");
    fprintf(fp, "BM%c%c%c%c%c%c%c%c%c", 0, 0, 0, 0, 0, 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c", 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);

    // Create a bitmap data array
    unsigned char data[WIDTH * HEIGHT * 3];

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Calculate the complex number corresponding to the pixel
            double cx = X_MIN + (X_MAX - X_MIN) * x / WIDTH;
            double cy = Y_MIN + (Y_MAX - Y_MIN) * y / HEIGHT;
            double complex c = cx + cy * I;

            // Iterate the complex number to determine if it is in the Mandelbrot set
            double complex z = 0;
            int iter = 0;
            while (cabs(z) < 2 && iter < MAX_ITER) {
                z = z * z + c;
                iter++;
            }

            // If the complex number is in the Mandelbrot set, set the pixel to black
            if (iter == MAX_ITER) {
                data[3 * (y * WIDTH + x) + 0] = 0;
                data[3 * (y * WIDTH + x) + 1] = 0;
                data[3 * (y * WIDTH + x) + 2] = 0;
            }
            // Otherwise, set the pixel to white
            else {
                data[3 * (y * WIDTH + x) + 0] = 255;
                data[3 * (y * WIDTH + x) + 1] = 255;
                data[3 * (y * WIDTH + x) + 2] = 255;
            }
        }
    }

    // Write the bitmap data array to the file
    fwrite(data, sizeof(data), 1, fp);

    // Close the file
    fclose(fp);

    return 0;
}