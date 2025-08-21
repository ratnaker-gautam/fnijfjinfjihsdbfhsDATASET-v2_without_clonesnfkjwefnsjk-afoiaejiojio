//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    int start_row;
    int end_row;
    unsigned char *image;
} ThreadData;

void *generate_fractal(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int start_row = data->start_row;
    int end_row = data->end_row;
    unsigned char *image = data->image;

    for (int y = start_row; y < end_row; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double scaled_x = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double scaled_y = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double a = scaled_x;
            double b = scaled_y;
            int iteration = 0;
            while (iteration < MAX_ITER && (a * a + b * b) < 4.0) {
                double temp_a = a * a - b * b + scaled_x;
                b = 2 * a * b + scaled_y;
                a = temp_a;
                iteration++;
            }

            unsigned char color = (unsigned char)(255 * iteration / MAX_ITER);
            image[(y * WIDTH + x) * 3 + 0] = color; // Red
            image[(y * WIDTH + x) * 3 + 1] = color; // Green
            image[(y * WIDTH + x) * 3 + 2] = color; // Blue
        }
    }
    return NULL;
}

void save_image(const char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 3, WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main() {
    unsigned char *image = malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    pthread_t threads[4];
    ThreadData thread_data[4];
    int rows_per_thread = HEIGHT / 4;

    for (int i = 0; i < 4; i++) {
        thread_data[i].start_row = i * rows_per_thread;
        thread_data[i].end_row = (i + 1) * rows_per_thread;
        thread_data[i].image = image;
        pthread_create(&threads[i], NULL, generate_fractal, &thread_data[i]);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    save_image("fractal.ppm", image);
    free(image);
    printf("Fractal image generated and saved as 'fractal.ppm'\n");
    return EXIT_SUCCESS;
}