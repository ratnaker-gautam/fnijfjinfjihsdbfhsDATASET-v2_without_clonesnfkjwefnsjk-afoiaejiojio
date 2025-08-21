//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void save_image(const char *filename, unsigned char *image) {
    int file = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (file < 0) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    // Write a simple BMP header
    unsigned char header[54] = {
        'B', 'M',  // Signature
        0, 0, 0, 0, // Image file size in bytes
        0, 0,       // Reserved 1
        0, 0,       // Reserved 2
        54, 0, 0, 0, // Start of pixel array
        40, 0, 0, 0, // DIB header size
        WIDTH & 0xFF, (WIDTH >> 8) & 0xFF, (WIDTH >> 16) & 0xFF, (WIDTH >> 24) & 0xFF,
        HEIGHT & 0xFF, (HEIGHT >> 8) & 0xFF, (HEIGHT >> 16) & 0xFF, (HEIGHT >> 24) & 0xFF,
        1, 0,       // Number of color planes
        24, 0,      // Bits per pixel
        0, 0, 0, 0, // No compression
        0, 0, 0, 0, // Size of raw bitmap data (can be 0 for BMP)
        0, 0, 0, 0, // Print resolution
        0, 0, 0, 0, // Print resolution
        0, 0, 0, 0, // Number of colors in the palette
        0, 0, 0, 0  // Important colors
    };

    // Set the file size
    int filesize = 54 + 3 * WIDTH * HEIGHT;
    header[2] = (filesize & 0xFF);
    header[3] = ((filesize >> 8) & 0xFF);
    header[4] = ((filesize >> 16) & 0xFF);
    header[5] = ((filesize >> 24) & 0xFF);

    // Write header to file
    write(file, header, sizeof(header));
    // Write pixel data (remember BMP uses BGRA format)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            unsigned char r = image[(y * WIDTH + x) * 3 + 0];
            unsigned char g = image[(y * WIDTH + x) * 3 + 1];
            unsigned char b = image[(y * WIDTH + x) * 3 + 2];
            write(file, &b, 1);
            write(file, &g, 1);
            write(file, &r, 1);
        }
    }

    close(file);
}

void generate_fractal(unsigned char *image) {
    double x, y, zx, zy, zx_new;
    for (int pixelY = 0; pixelY < HEIGHT; pixelY++) {
        for (int pixelX = 0; pixelX < WIDTH; pixelX++) {
            x = (pixelX - WIDTH / 2.0) * 4.0 / WIDTH; // Scale pixel coord to x coordinate
            y = (pixelY - HEIGHT / 2.0) * 4.0 / HEIGHT; // Scale pixel coord to y coordinate
            zx = zx_new = 0.0;
            zy = 0.0;
            int iteration = 0;

            while (zx * zx + zy * zy < 4.0 && iteration < MAX_ITER) {
                zx_new = zx * zx - zy * zy + x;
                zy = 2.0 * zx * zy + y;
                zx = zx_new;
                iteration++;
            }

            // Color based on the number of iterations
            int color = (iteration == MAX_ITER) ? 0 : (255 * iteration) / MAX_ITER;
            image[(pixelY * WIDTH + pixelX) * 3 + 0] = color; // R
            image[(pixelY * WIDTH + pixelX) * 3 + 1] = 0;     // G
            image[(pixelY * WIDTH + pixelX) * 3 + 2] = color; // B
        }
    }
}

int main() {
    unsigned char *image = malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Failed to allocate memory for image\n");
        return EXIT_FAILURE;
    }

    generate_fractal(image);
    save_image("fractal.bmp", image);

    free(image);
    printf("Fractal image generated as 'fractal.bmp'\n");
    return 0;
}