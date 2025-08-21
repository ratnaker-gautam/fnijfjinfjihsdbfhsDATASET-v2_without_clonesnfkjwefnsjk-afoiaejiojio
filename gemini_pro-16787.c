//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: secure
#include <complex.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.5
#define Y_MAX 1.5
#define MAX_ITER 256

int main(int argc, char** argv) {
    // Check input arguments
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <width> <height> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Parse input arguments
    int width = atoi(argv[1]);
    int height = atoi(argv[2]);
    const char* output_file = argv[3];

    // Create output file
    FILE* fp = fopen(output_file, "wb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Write header
    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    // Initialize complex plane
    double dx = (X_MAX - X_MIN) / width;
    double dy = (Y_MAX - Y_MIN) / height;
    double complex c_plane[width][height];
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            c_plane[x][y] = X_MIN + x * dx + (Y_MAX - y * dy) * I;
        }
    }

    // Iterate over complex plane
    unsigned char pixel[width][height];
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            double complex z = 0;
            int n = 0;
            while (n < MAX_ITER && cabs(z) < 2) {
                z = z * z + c_plane[x][y];
                n++;
            }
            pixel[x][y] = (n == MAX_ITER) ? 0 : 255 * n / MAX_ITER;
        }
    }

    // Write pixels to output file
    fwrite(pixel, sizeof(pixel), 1, fp);

    // Close output file
    fclose(fp);

    return EXIT_SUCCESS;
}