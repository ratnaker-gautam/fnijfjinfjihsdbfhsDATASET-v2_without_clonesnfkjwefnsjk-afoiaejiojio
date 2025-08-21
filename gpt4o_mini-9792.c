//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    unsigned char r, g, b;
} Color;

Color createColor(int r, int g, int b) {
    Color color;
    color.r = r;
    color.g = g;
    color.b = b;
    return color;
}

void savePPM(const char *filename, unsigned char *image) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Error opening file for writing.\n");
        return;
    }
    
    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, f);
    fclose(f);
}

Color mandelbrotColor(int x, int y) {
    double zx, zy, cX, cY, tmp;
    zx = zy = 0;
    cX = (x - WIDTH / 2.0) * 4.0 / WIDTH;
    cY = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;

    int iter;
    for (iter = 0; iter < MAX_ITER; iter++) {
        if (zx * zx + zy * zy > 4.0) break;

        tmp = zx * zx - zy * zy + cX;
        zy = 2.0 * zx * zy + cY;
        zx = tmp;
    }

    if (iter == MAX_ITER) {
        return createColor(0, 0, 0); // Black for points inside the set
    }

    return createColor((iter % 256), (iter * 2 % 256), (iter * 4 % 256));  // Color based on iteration count
}

void generateMandelbrot(unsigned char *image) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            Color col = mandelbrotColor(x, y);
            int index = (x + y * WIDTH) * 3;
            image[index] = col.r;
            image[index + 1] = col.g;
            image[index + 2] = col.b;
        }
    }
}

int main() {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (image == NULL) {
        fprintf(stderr, "Error allocating memory for image.\n");
        return 1;
    }

    generateMandelbrot(image);
    
    savePPM("mandelbrot.ppm", image);
    
    free(image);
    printf("Mandelbrot set image generated: mandelbrot.ppm\n");

    return 0;
}