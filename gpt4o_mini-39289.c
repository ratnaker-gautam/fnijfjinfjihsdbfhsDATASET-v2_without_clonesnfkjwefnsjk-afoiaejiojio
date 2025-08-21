//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000
#define ZOOM 1

void generate_mandelbrot(const char* filename) {
    FILE* image = fopen(filename, "w");
    if (!image) {
        perror("Failed to create image file");
        exit(1);
    }

    // PPM Header
    fprintf(image, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Loop through each pixel
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 0, zy = 0; // Complex number parts
            double cX = (x - WIDTH / 2.0) / (0.5 * ZOOM * WIDTH);
            double cY = (y - HEIGHT / 2.0) / (0.5 * ZOOM * HEIGHT);

            int iter;
            for (iter = 0; iter < MAX_ITER; iter++) {
                double tmp = zx * zx - zy * zy + cX;
                zy = 2.0 * zx * zy + cY;
                zx = tmp;

                if (zx * zx + zy * zy > 4.0) break; // Escape condition
            }

            // Color mapping based on iterations
            int r, g, b;
            if (iter == MAX_ITER) {
                // Inside the set
                r = g = b = 0;
            } else {
                r = (iter % 256);
                g = (iter * 5) % 256;
                b = (iter * 9) % 256;
            }

            // Write pixel to the image
            fprintf(image, "%d %d %d ", r, g, b);
        }
    }

    fclose(image);
    printf("Fractal generated successfully as %s\n", filename);
}

int main(int argc, char* argv[]) {
    // Futuristic console title
    printf("----------------------------------------------------\n");
    printf("              Quantum Fractal Generator             \n");
    printf("               Version 2.0 - 2048-10-04            \n");
    printf("----------------------------------------------------\n");

    // Validate user input
    if (argc != 2) {
        printf("Usage: %s <output_filename>\n", argv[0]);
        return 1;
    }

    // Generate Mandelbrot fractal image
    generate_mandelbrot(argv[1]);

    return 0;
}