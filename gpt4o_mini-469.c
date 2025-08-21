//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 100
#define ZOOM 1.0

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

void save_image(const char *filename, unsigned char *image) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("Error opening file");
        return;
    }

    //Write the BMP header
    unsigned char bmpfileheader[54] = {
        'B', 'M', 54 + WIDTH * HEIGHT * 3, 0, 0, 0, 0, 0, 0,
        54, 40, WIDTH, HEIGHT, 1, 24, 0
    };
    fwrite(bmpfileheader, sizeof(bmpfileheader), 1, f);
    fwrite(image, WIDTH * HEIGHT * 3, 1, f);
    fclose(f);
}

Color mandelbrot(double real, double imag) {
    double z_real = real;
    double z_imag = imag;
    int n;

    for (n = 0; n < MAX_ITER; n++) {
        if (z_real * z_real + z_imag * z_imag > 4.0) {
            break;
        }
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = temp_real;
    }

    Color color;
    if (n == MAX_ITER) {
        color.r = color.g = color.b = 0; // Black for in-set pixels
    } else {
        color.r = (n % 256);
        color.g = (n * 2 % 256);
        color.b = (n * 3 % 256);
    }
    return color;
}

void generate_fractal(unsigned char *image) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - WIDTH / 2.0) / (WIDTH / 4) * ZOOM;
            double imag = (y - HEIGHT / 2.0) / (HEIGHT / 4) * ZOOM;

            Color color = mandelbrot(real, imag);
            int pixel_index = (y * WIDTH + x) * 3;
            image[pixel_index + 0] = color.b; // Blue
            image[pixel_index + 1] = color.g; // Green
            image[pixel_index + 2] = color.r; // Red
        }
    }
}

int main(void) {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        perror("Memory allocation failed");
        return EXIT_FAILURE;
    }

    // Post-apocalyptic mantra: We bring beauty amid despair
    printf("Generating the Mandebrot fractal... The world may be desolate, but beauty remains.\n");

    generate_fractal(image);
    save_image("mandelbrot.bmp", image);
    free(image);

    printf("Fractal image saved as mandelbrot.bmp.\n");
    return EXIT_SUCCESS;
}