//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void generate_fractal(char *image_data, int width, int height);
void write_ppm(const char *filename, char *image_data, int width, int height);
void cyberpunk_colors(int iter, unsigned char *r, unsigned char *g, unsigned char *b);

int main() {
    char *image_data = (char *)malloc(WIDTH * HEIGHT * 3);
    if (!image_data) {
        fprintf(stderr, "Memory allocation failure!\n");
        return EXIT_FAILURE;
    }

    generate_fractal(image_data, WIDTH, HEIGHT);
    write_ppm("cyberpunk_fractal.ppm", image_data, WIDTH, HEIGHT);

    free(image_data);
    return EXIT_SUCCESS;
}

void generate_fractal(char *image_data, int width, int height) {
    double x, y, x0, y0, xtemp;
    int iter;
    double xmin = -2.0, xmax = 1.0, ymin = -1.5, ymax = 1.5;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            x0 = xmin + j * (xmax - xmin) / (width - 1);
            y0 = ymin + i * (ymax - ymin) / (height - 1);
            x = 0.0;
            y = 0.0;
            iter = 0;

            while (x*x + y*y < 4 && iter < MAX_ITER) {
                xtemp = x*x - y*y + x0;
                y = 2*x*y + y0;
                x = xtemp;
                iter++;
            }

            unsigned char r, g, b;
            cyberpunk_colors(iter, &r, &g, &b);
            image_data[(i * width + j) * 3 + 0] = r;
            image_data[(i * width + j) * 3 + 1] = g;
            image_data[(i * width + j) * 3 + 2] = b;
        }
    }
}

void cyberpunk_colors(int iter, unsigned char *r, unsigned char *g, unsigned char *b) {
    // Analyzing the iteration count to give a cyberpunk color palette
    if (iter < MAX_ITER) {
        *r = (iter * 7) % 256;      // red component based on iterations
        *g = (iter * 5) % 256;      // green component based on iterations
        *b = (iter * 3) % 256;      // blue component based on iterations
    } else {
        *r = *g = *b = 0;           // black for points that don't escape
    }
}

void write_ppm(const char *filename, char *image_data, int width, int height) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, "Unable to open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P6\n%d %d\n255\n", width, height);
    fwrite(image_data, 3, width * height, fp);
    fclose(fp);
}