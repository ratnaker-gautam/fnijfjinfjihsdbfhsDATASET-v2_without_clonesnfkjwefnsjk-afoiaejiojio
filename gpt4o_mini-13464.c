//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void save_image(const char *filename, uint8_t *image) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    // Create BMP header
    uint8_t bmpfileheader[14] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 0, 0
    };
    uint32_t filesize = 54 + 3 * WIDTH * HEIGHT;  
    bmpfileheader[2] = (uint8_t)(filesize);
    bmpfileheader[3] = (uint8_t)(filesize >> 8);
    bmpfileheader[4] = (uint8_t)(filesize >> 16);
    bmpfileheader[5] = (uint8_t)(filesize >> 24);
    
    fwrite(bmpfileheader, sizeof(uint8_t), 14, f);

    uint8_t bmpinfoheader[40] = {
        40, 0, 0, 0,
        (uint8_t)(WIDTH), (uint8_t)(WIDTH >> 8), (uint8_t)(WIDTH >> 16), (uint8_t)(WIDTH >> 24),
        (uint8_t)(HEIGHT), (uint8_t)(HEIGHT >> 8), (uint8_t)(HEIGHT >> 16), (uint8_t)(HEIGHT >> 24),
        1, 0, 24, 0
    };
    fwrite(bmpinfoheader, sizeof(uint8_t), 40, f);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = (x + (HEIGHT - 1 - y) * WIDTH) * 3;
            fwrite(&image[index + 2], sizeof(uint8_t), 1, f); // R
            fwrite(&image[index + 1], sizeof(uint8_t), 1, f); // G
            fwrite(&image[index + 0], sizeof(uint8_t), 1, f); // B
        }
    }

    fclose(f);
}

void generate_mandelbrot(uint8_t *image) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double c_real = real;
            double c_imag = imag;

            int iter = 0;
            while (iter < MAX_ITER) {
                double real2 = real * real;
                double imag2 = imag * imag;
                if (real2 + imag2 > 4.0) break;

                imag = 2 * real * imag + c_imag;
                real = real2 - imag2 + c_real;
                iter++;
            }

            int color = (iter == MAX_ITER) ? 0 : 255 * iter / MAX_ITER;
            image[(x + y * WIDTH) * 3 + 0] = color; // R
            image[(x + y * WIDTH) * 3 + 1] = color; // G
            image[(x + y * WIDTH) * 3 + 2] = color; // B
        }
    }
}

int main() {
    uint8_t *image = malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        perror("Failed to allocate memory for image");
        return EXIT_FAILURE;
    }

    printf("Generating Mandelbrot Set...\n");
    generate_mandelbrot(image);

    save_image("mandelbrot.bmp", image);
    printf("Mandelbrot image saved as mandelbrot.bmp\n");

    free(image);
    return 0;
}