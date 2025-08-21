//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <pthread.h>

#define WIDTH 1024
#define HEIGHT 1024
#define MAX_ITERATIONS 1000

typedef struct {
    int x;
    int y;
    int iterations;
} pixel_t;

void *draw_pixel(void *arg) {
    pixel_t *pixel = (pixel_t *)arg;
    double complex c = pixel->x / WIDTH * 4 - 2 + (pixel->y / HEIGHT * 4 - 2) * I;
    double complex z = 0;
    int i;
    for (i = 0; i < MAX_ITERATIONS; i++) {
        z = z * z + c;
        if (cabs(z) > 2) {
            break;
        }
    }
    pixel->iterations = i;
    return NULL;
}

int main() {
    pthread_t threads[WIDTH * HEIGHT];
    pixel_t pixels[WIDTH * HEIGHT];
    int i;
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].x = i % WIDTH;
        pixels[i].y = i / WIDTH;
        pthread_create(&threads[i], NULL, draw_pixel, &pixels[i]);
    }
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        pthread_join(threads[i], NULL);
    }
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        int color = 255 * pixels[i].iterations / MAX_ITERATIONS;
        fprintf(fp, "%d %d %d\n", color, color, color);
    }
    fclose(fp);
    return 0;
}