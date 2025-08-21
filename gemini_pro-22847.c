//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <pthread.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 256

typedef struct {
    int x, y;
    double complex c;
} pixel_data;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int image[HEIGHT][WIDTH];

void *fractal_generator(void *arg) {
    pixel_data *data = (pixel_data *)arg;
    int x = data->x, y = data->y;
    double complex c = data->c;

    int iter = 0;
    double complex z = 0;
    while (iter < MAX_ITER && cabs(z) < 2) {
        z = z*z + c;
        iter++;
    }

    pthread_mutex_lock(&mutex);
    image[y][x] = iter;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[WIDTH * HEIGHT];

    // Initialize the complex plane
    double complex xmin = -2.0, xmax = 1.0;
    double complex ymin = -1.2, ymax = 1.2;
    double complex step = (xmax - xmin) / WIDTH * (ymax - ymin) / HEIGHT;

    // Create the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel_data data = { .x = x, .y = y, .c = xmin + x * step };
            pthread_create(&threads[y * WIDTH + x], NULL, fractal_generator, &data);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Write the image to a file
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iter = image[y][x];
            int color = 255 * iter / MAX_ITER;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);

    return 0;
}