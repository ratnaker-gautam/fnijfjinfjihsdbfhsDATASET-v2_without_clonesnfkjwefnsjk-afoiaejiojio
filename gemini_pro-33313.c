//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_ITERATIONS 256

static void write_pgm(const char *filename, unsigned char *data, int width, int height)
{
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P2\n%d %d\n255\n", width, height);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            fprintf(fp, "%d ", data[y * width + x]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

static void generate_fractal(unsigned char *data, int width, int height)
{
    double center_x = -0.5;
    double center_y = 0.0;
    double scale = 3.0;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double c_re = center_x + (x - width / 2) * scale / width;
            double c_im = center_y + (y - height / 2) * scale / height;
            double z_re = 0.0;
            double z_im = 0.0;

            int iterations = 0;
            while (iterations < MAX_ITERATIONS && z_re * z_re + z_im * z_im < 4.0) {
                double temp = z_re * z_re - z_im * z_im + c_re;
                z_im = 2.0 * z_re * z_im + c_im;
                z_re = temp;
                iterations++;
            }

            data[y * width + x] = (iterations < MAX_ITERATIONS) ? 255 : 0;
        }
    }
}

int main(void)
{
    unsigned char *data = malloc(WIDTH * HEIGHT * sizeof(unsigned char));
    if (data == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    generate_fractal(data, WIDTH, HEIGHT);
    write_pgm("fractal.pgm", data, WIDTH, HEIGHT);

    free(data);
    return 0;
}