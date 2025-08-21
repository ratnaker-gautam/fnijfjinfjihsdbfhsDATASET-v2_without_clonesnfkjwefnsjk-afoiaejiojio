//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Color;

Color get_color(int iter) {
    Color color;
    if (iter == MAX_ITER) {
        color.r = 0;
        color.g = 0;
        color.b = 0; // Black color for points in the set
    } else {
        color.r = (iter % 256);
        color.g = (255 - (iter % 256));
        color.b = (iter * 5) % 256; // A beautiful blend of colors
    }
    return color;
}

void generate_fractal(uint8_t *image) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double zx = 0;
            double zy = 0;
            double cX = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double cY = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            int iter = 0;
            while (zx * zx + zy * zy < 4 && iter < MAX_ITER) {
                double tmp = zx * zx - zy * zy + cX;
                zy = 2.0 * zx * zy + cY;
                zx = tmp;
                iter++;
            }
            Color color = get_color(iter);
            image[(x + y * WIDTH) * 3 + 0] = color.r;
            image[(x + y * WIDTH) * 3 + 1] = color.g;
            image[(x + y * WIDTH) * 3 + 2] = color.b;
        }
    }
}

void save_image(const char *filename, uint8_t *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Could not open file for writing\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 3, WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main() {
    uint8_t *image = malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    generate_fractal(image);
    
    save_image("fractal.ppm", image);

    printf("Fractal image generated as 'fractal.ppm'\n");
    
    free(image);
    return 0;
}