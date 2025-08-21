//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_THREADS 4

typedef struct {
    int thread_id;
    int start_row;
    int end_row;
} thread_data_t;

void *generate_pixels(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int thread_id = data->thread_id;
    int start_row = data->start_row;
    int end_row = data->end_row;

    for (int y = start_row; y < end_row; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int pixel_value = rand() % 256; // Generate a random pixel value between 0 and 255
            printf("%d ", pixel_value);
        }
        printf("\n");
    }

    return NULL;
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].start_row = i * (HEIGHT / NUM_THREADS);
        data[i].end_row = (i + 1) * (HEIGHT / NUM_THREADS) - 1;

        pthread_create(&threads[i], NULL, generate_pixels, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}