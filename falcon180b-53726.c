//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: excited
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define MAX_THREADS 8

typedef struct {
    int x, y;
    int threadID;
} ThreadData;

void* threadFunction(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int x = data->x;
    int y = data->y;
    int threadID = data->threadID;

    int iterations = 0;
    while (iterations < MAX_ITERATIONS && x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        double real = x / WIDTH;
        double imag = y / HEIGHT;

        double zx = 0, zy = 0;
        for (int i = 0; i < iterations; i++) {
            double temp = zx * zx - zy * zy + real;
            zy = 2 * zx * zy + imag;
            zx = temp;
        }

        iterations++;

        if (zx * zx + zy * zy > 4) {
            return NULL;
        }

        x += (int)(zx / ((double)iterations * 0.5));
        y += (int)(zy / ((double)iterations * 0.5));
    }

    return (void*)1;
}

int main() {
    srand(time(NULL));

    int numThreads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < numThreads; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        ThreadData data;
        data.x = x;
        data.y = y;
        data.threadID = i;

        pthread_create(&threads[i], NULL, threadFunction, &data);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}