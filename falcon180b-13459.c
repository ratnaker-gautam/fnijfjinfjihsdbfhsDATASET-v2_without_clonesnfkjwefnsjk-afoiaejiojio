//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_THREADS 8
#define THREAD_STACK_SIZE 1024 * 1024

typedef struct {
    int id;
    int x, y;
    int width, height;
} thread_data_t;

void *generate_fractal(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    int start_x = data->x;
    int end_x = start_x + data->width;
    int start_y = data->y;
    int end_y = start_y + data->height;

    for (int x = start_x; x < end_x; x++) {
        for (int y = start_y; y < end_y; y++) {
            // TODO: generate fractal
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].width = WIDTH / MAX_THREADS;
        data[i].height = HEIGHT / MAX_THREADS;

        int x = i * data[i].width;
        int y = i * data[i].height;

        data[i].x = x;
        data[i].y = y;

        pthread_create(&threads[i], NULL, generate_fractal, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}