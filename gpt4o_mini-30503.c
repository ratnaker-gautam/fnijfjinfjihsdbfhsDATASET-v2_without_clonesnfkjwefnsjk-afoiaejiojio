//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 255

// Function to map pixel coordinate to complex number
void map_pixel_to_complex(int x, int y, double *real, double *imag) {
    *real = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Map x to [-2, 2]
    *imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT; // Map y to [-2, 2]
}

// Function to calculate the Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = 0.0, z_imag = 0.0;
    int iteration;

    for (iteration = 0; iteration < MAX_ITER; iteration++) {
        double z_real_squared = z_real * z_real;
        double z_imag_squared = z_imag * z_imag;

        if (z_real_squared + z_imag_squared > 4.0) {
            break;
        }

        z_imag = 2.0 * z_real * z_imag + imag;
        z_real = z_real_squared - z_imag_squared + real;
    }

    return iteration;
}

// Function to create an image and write to a PPM file
void create_fractal_image(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    
    uint8_t pixel[3];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real, imag;
            map_pixel_to_complex(x, y, &real, &imag);
            int iteration = mandelbrot(real, imag);

            // Color based on the iteration count
            if (iteration < MAX_ITER) {
                pixel[0] = (uint8_t)(iteration % 256);  // Red
                pixel[1] = (uint8_t)(iteration % 256);  // Green
                pixel[2] = (uint8_t)(255 * iteration / MAX_ITER);  // Blue
            } else {
                pixel[0] = pixel[1] = pixel[2] = 0; // Black
            }

            fwrite(pixel, sizeof(uint8_t), 3, file);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <output.ppm>\n", argv[0]);
        return EXIT_FAILURE;
    }

    create_fractal_image(argv[1]);
    printf("Fractal image generated: %s\n", argv[1]);
    return EXIT_SUCCESS;
}