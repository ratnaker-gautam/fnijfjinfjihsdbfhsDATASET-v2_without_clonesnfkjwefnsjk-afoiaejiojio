//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

#define NUM_THREADS 4

typedef struct {
    int x, y;
} Point;

typedef struct {
    int thread_id;
    int start_y;
    int end_y;
} ThreadData;

void *generate_pixels(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int thread_id = data->thread_id;
    int start_y = data->start_y;
    int end_y = data->end_y;

    for (int y = start_y; y < end_y; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = sin(x / 50.0) * cos(y / 50.0);
            printf("%d ", value % 256);
        }
        printf("\n");
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
        data[i].start_y = i * HEIGHT / NUM_THREADS;
        data[i].end_y = (i + 1) * HEIGHT / NUM_THREADS;

        pthread_create(&threads[i], NULL, generate_pixels, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}