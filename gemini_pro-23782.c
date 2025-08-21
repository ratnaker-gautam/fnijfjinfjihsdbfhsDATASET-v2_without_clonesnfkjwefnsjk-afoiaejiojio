//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <pthread.h>

#define WIDTH 1024
#define HEIGHT 768
#define MAX_ITER 1000

static double zoom = 1.0;
static double offsetX = 0.0;
static double offsetY = 0.0;

static int image[WIDTH * HEIGHT];

static void *fractal(void *arg) {
    int i, j;
    double x, y, cx, cy, zx, zy;
    int iter;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            x = 1.5 * (i - WIDTH / 2) / (0.5 * zoom * WIDTH) + offsetX;
            y = (j - HEIGHT / 2) / (0.5 * zoom * HEIGHT) + offsetY;

            cx = x;
            cy = y;
            zx = 0.0;
            zy = 0.0;
            iter = 0;

            while (zx * zx + zy * zy < 4 && iter < MAX_ITER) {
                zy = 2 * zx * zy + cy;
                zx = zx * zx - zy * zy + cx;
                iter++;
            }

            image[i + j * WIDTH] = iter;
        }
    }

    return NULL;
}

int main() {
    pthread_t thread;
    int i, j;

    pthread_create(&thread, NULL, fractal, NULL);
    pthread_join(thread, NULL);

    FILE *f = fopen("fractal.ppm", "wb");
    fprintf(f, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        j = image[i];
        fprintf(f, "%d %d %d\n", j, j, j);
    }
    fclose(f);

    return 0;
}