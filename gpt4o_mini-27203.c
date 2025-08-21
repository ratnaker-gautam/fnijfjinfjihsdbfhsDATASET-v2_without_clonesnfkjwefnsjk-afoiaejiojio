//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    uint8_t r, g, b;
} Color;

Color getColor(int iterations) {
    Color color;
    if (iterations < MAX_ITER) {
        color.r = (iterations % 256);
        color.g = (iterations * 5 % 256);
        color.b = (iterations * 10 % 256);
    } else {
        color.r = color.g = color.b = 0; // Color for points in the set
    }
    return color;
}

void generateFractal(const char *filename, double xMin, double xMax, double yMin, double yMax) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error opening file");
        return;
    }

    // Write BMP header
    uint32_t headers[13] = {
        0x4D42,    // Identifier
        0,         // File size - will be filled later
        0,         // Reserved
        0,         // Reserved
        54,        // Offset to pixel data
        40,        // DIB header size
        WIDTH,     // Width
        HEIGHT,    // Height
        1 | (24 << 16), // Planes and bits per pixel
        0,         // Compression
        0,         // Image size - can be 0 for uncompressed
        0,         // X pixels per meter
        0,         // Y pixels per meter
        0,         // Total colors
        0          // Important colors
    };

    // Calculate file size and assign to headers
    headers[1] = 54 + (WIDTH * HEIGHT * 3);
    fwrite(headers, sizeof(uint32_t), 13, fp);

    // Allocate memory for image data
    uint8_t *imageData = (uint8_t *)malloc(WIDTH * HEIGHT * 3);
    if (!imageData) {
        perror("Memory allocation failed");
        fclose(fp);
        return;
    }

    // Generate fractal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 0.0;
            double zy = 0.0;
            double cX = xMin + x * (xMax - xMin) / WIDTH;
            double cY = yMin + y * (yMax - yMin) / HEIGHT;
            int iterations = 0;

            while (zx * zx + zy * zy < 4.0 && iterations < MAX_ITER) {
                double tmp = zx * zx - zy * zy + cX;
                zy = 2.0 * zx * zy + cY;
                zx = tmp;
                iterations++;
            }

            Color color = getColor(iterations);
            int pixelIndex = (x + y * WIDTH) * 3;

            imageData[pixelIndex + 0] = color.b; // Blue channel
            imageData[pixelIndex + 1] = color.g; // Green channel
            imageData[pixelIndex + 2] = color.r; // Red channel
        }
    }

    // Write pixel data to BMP
    fwrite(imageData, 3, WIDTH * HEIGHT, fp);
    free(imageData);
    fclose(fp);
}

int main() {
    double xMin = -2.0;
    double xMax = 2.0;
    double yMin = -2.0;
    double yMax = 2.0;

    generateFractal("fractal.bmp", xMin, xMax, yMin, yMax);

    printf("Fractal generated successfully in 'fractal.bmp'\n");
    return 0;
}