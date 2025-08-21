//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <complex.h>
#include <math.h>
#include <pthread.h>
#include <time.h>

#define WIDTH 1024
#define HEIGHT 1024
#define MAX_ITER 256
#define ZOOM 1.0
#define OFFSET_X 0.0
#define OFFSET_Y 0.0

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point start;
    point end;
} rectangle;

typedef struct {
    uint8_t *pixels;
    rectangle rect;
    double zoom;
    double offset_x;
    double offset_y;
} fractal_params;

void *generate_fractal(void *args) {
    fractal_params *params = (fractal_params *)args;

    for (int y = params->rect.start.y; y < params->rect.end.y; y++) {
        for (int x = params->rect.start.x; x < params->rect.end.x; x++) {
            double c_re = (x - WIDTH / 2) * params->zoom + params->offset_x;
            double c_im = (y - HEIGHT / 2) * params->zoom + params->offset_y;
            double z_re = 0.0;
            double z_im = 0.0;
            int iter = 0;

            while (z_re * z_re + z_im * z_im < 4.0 && iter < MAX_ITER) {
                double temp = z_re * z_re - z_im * z_im + c_re;
                z_im = 2.0 * z_re * z_im + c_im;
                z_re = temp;
                iter++;
            }

            if (iter == MAX_ITER) {
                params->pixels[y * WIDTH + x] = 0;
            } else {
                params->pixels[y * WIDTH + x] = 255 * (iter / (double)MAX_ITER);
            }
        }
    }

    return NULL;
}

int main() {
    uint8_t *pixels = malloc(WIDTH * HEIGHT);
    rectangle rect = {{0, 0}, {WIDTH, HEIGHT}};
    fractal_params params = {pixels, rect, ZOOM, OFFSET_X, OFFSET_Y};

    pthread_t threads[8];
    for (int i = 0; i < 8; i++) {
        pthread_create(&threads[i], NULL, generate_fractal, &params);
    }

    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    FILE *file = fopen("fractal.bmp", "wb");
    fprintf(file, "BM");
    fprintf(file, "%c%c%c%c", 0, 0, 0, 54);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 40);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 28);
    fprintf(file, "%c%c", 0, 4);
    fprintf(file, "%c%c", 0, 0);
    fprintf(file, "%c%c", 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 1);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 8);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", WIDTH, 0, 0, 0);
    fprintf(file, "%c%c%c%c", HEIGHT, 0, 0, 0);
    fprintf(file, "%c%c", 0, 1);
    fprintf(file, "%c%c", 0, 8);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(file, "%c%c%c%c", 0, 0, 0, 0);

    for (int y = HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(file, "%c", pixels[y * WIDTH + x]);
        }
    }

    fclose(file);
    free(pixels);

    return 0;
}