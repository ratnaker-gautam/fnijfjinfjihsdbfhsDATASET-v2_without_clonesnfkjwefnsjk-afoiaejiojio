//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000
#define NUM_PIXELS (WIDTH * HEIGHT)
#define NUM_THREADS 4

struct thread_data {
    int id;
    int start_row;
    int end_row;
};

void *generate_pixels(void *arg) {
    struct thread_data *data = arg;
    int id = data->id;
    int start_row = data->start_row;
    int end_row = data->end_row;

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int x = j + i * WIDTH;
            int r = rand() % 256;
            int g = rand() % 256;
            int b = rand() % 256;
            int pixel = (r << 16) | (g << 8) | b;
            printf("%d,%d,%d\n", x, i, pixel);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    int rows_per_thread = HEIGHT / num_threads;

    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start_row = i * rows_per_thread;
        data[i].end_row = (i == num_threads - 1)? HEIGHT : data[i].start_row + rows_per_thread;

        pthread_create(&threads[i], NULL, generate_pixels, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}