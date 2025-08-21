//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct {
    int x;
    int y;
    int iter;
} pixel_t;

void *fractal_thread(void *arg) {
    pixel_t *pixel = (pixel_t *)arg;

    double cx = (pixel->x - WIDTH / 2.0) / (WIDTH / 4.0);
    double cy = (pixel->y - HEIGHT / 2.0) / (HEIGHT / 4.0);

    double zx = cx;
    double zy = cy;

    int iter = 0;
    while (iter < MAX_ITER && zx * zx + zy * zy < 4.0) {
        double tmp = zx * zx - zy * zy + cx;
        zy = 2.0 * zx * zy + cy;
        zx = tmp;
        iter++;
    }

    pixel->iter = iter;

    return NULL;
}

int main() {
    pthread_t threads[WIDTH * HEIGHT];

    // Create the threads
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel_t *pixel = malloc(sizeof(pixel_t));
            pixel->x = x;
            pixel->y = y;
            pthread_create(&threads[y * WIDTH + x], NULL, fractal_thread, pixel);
        }
    }

    // Join the threads
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pthread_join(threads[y * WIDTH + x], NULL);
        }
    }

    // Write the image to a file
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel_t *pixel = &threads[y * WIDTH + x];
            int color = 255 - (pixel->iter * 255 / MAX_ITER);
            fprintf(fp, "%d %d %d\n", color, color, color);
        }
    }
    fclose(fp);

    return 0;
}