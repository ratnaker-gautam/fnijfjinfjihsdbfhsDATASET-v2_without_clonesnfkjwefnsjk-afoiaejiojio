//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <pthread.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define ZOOM 1.5
#define OFFSET (0.5 - 1.0 / ZOOM)

typedef struct {
    int x, y;
    double complex c;
} pixel_t;

void *fractal_thread(void *arg) {
    pixel_t *pixel = (pixel_t *)arg;
    int iter = 0;
    double complex z = pixel->c;
    while (cabs(z) < 2 && iter < MAX_ITER) {
        z = z * z + pixel->c;
        iter++;
    }
    if (iter == MAX_ITER) {
        printf("(%d, %d): %d (black)\n", pixel->x, pixel->y, iter);
    } else {
        printf("(%d, %d): %d (white)\n", pixel->x, pixel->y, iter);
    }
    return NULL;
}

int main() {
    pthread_t threads[WIDTH * HEIGHT];
    pixel_t pixels[WIDTH * HEIGHT];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixels[y * WIDTH + x].x = x;
            pixels[y * WIDTH + x].y = y;
            pixels[y * WIDTH + x].c = OFFSET + ((x - WIDTH / 2) / (0.5 * ZOOM * WIDTH)) + ((y - HEIGHT / 2) / (0.5 * ZOOM * HEIGHT)) * I;
            pthread_create(&threads[y * WIDTH + x], NULL, fractal_thread, &pixels[y * WIDTH + x]);
        }
    }

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}