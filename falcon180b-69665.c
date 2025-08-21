//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define NUM_THREADS 4

typedef struct {
    int x, y;
    int thread_id;
} ThreadData;

void* thread_function(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    int x = data->x;
    int y = data->y;
    int thread_id = data->thread_id;

    for (int i = 0; i < HEIGHT; i++) {
        int index = i * WIDTH + x;
        int c = 0;
        for (int j = 0; j < MAX_ITERATIONS; j++) {
            double zx = 0;
            double zy = 0;
            double z = 0;

            if (j == 0) {
                zx = (double) rand() / RAND_MAX;
                zy = (double) rand() / RAND_MAX;
            } else {
                zx = zy * zy - zy + x;
                zy = 2 * zx * zy + y;
                z = zx * zx + zy * zy;
            }

            if (z * z > 4) {
                c++;
                break;
            }
        }

        if (c == 0) {
            printf("Thread %d: Pixel at (%d, %d) is part of the fractal.\n", thread_id, x, i);
        } else {
            printf("Thread %d: Pixel at (%d, %d) is not part of the fractal.\n", thread_id, x, i);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].x = i * WIDTH / NUM_THREADS;
        data[i].y = 0;
        data[i].thread_id = i;

        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}