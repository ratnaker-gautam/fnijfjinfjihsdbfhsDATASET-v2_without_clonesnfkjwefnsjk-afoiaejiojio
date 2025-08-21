//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <pthread.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct {
    int x;
    int y;
    double complex c;
    int iter;
} pixel_data;

void *generate_fractal(void *data) {
    pixel_data *pixel = (pixel_data *)data;

    double complex z = 0;
    for (int i = 0; i < MAX_ITER; i++) {
        z = z * z + pixel->c;
        if (cabs(z) > 2) {
            pixel->iter = i;
            break;
        }
    }

    return NULL;
}

int main() {
    double complex c = -0.7 + 0.27015i;
    double zoom = 1.0;
    int offset_x = 0;
    int offset_y = 0;

    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    pixel_data pixels[WIDTH * HEIGHT];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixels[y * WIDTH + x].x = x;
            pixels[y * WIDTH + x].y = y;
            pixels[y * WIDTH + x].c = c + (x - WIDTH / 2.0) * zoom / WIDTH + (y - HEIGHT / 2.0) * zoom / HEIGHT * I;
            pixels[y * WIDTH + x].iter = 0;
        }
    }

    pthread_t threads[8];
    for (int i = 0; i < 8; i++) {
        pthread_create(&threads[i], NULL, generate_fractal, &pixels[i * WIDTH * HEIGHT / 8]);
    }

    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iter = pixels[y * WIDTH + x].iter;
            if (iter == MAX_ITER) {
                fprintf(fp, "0 0 0 ");
            } else {
                int color = (int)(255.0 * iter / MAX_ITER);
                fprintf(fp, "%d %d %d ", color, color, color);
            }
        }
    }

    fclose(fp);

    return 0;
}