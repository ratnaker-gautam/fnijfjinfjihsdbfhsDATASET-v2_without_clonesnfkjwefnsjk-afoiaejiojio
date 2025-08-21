//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define WIDTH 50
#define HEIGHT 20

int weather[HEIGHT][WIDTH];
int new_weather[HEIGHT][WIDTH];

void *thread_func(void *arg) {
    int x = *(int*) arg;
    int start_y = 0;
    int end_y = HEIGHT - 1;

    while (1) {
        for (int y = start_y; y <= end_y; y++) {
            new_weather[y][x] = weather[y][x] + 1;
        }

        for (int y = start_y; y <= end_y; y++) {
            weather[y][x] = new_weather[y][x];
        }

        start_y++;
        end_y--;

        if (start_y >= end_y) {
            break;
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int x;

    for (x = 0; x < WIDTH; x++) {
        weather[0][x] = rand() % 10;
    }

    for (x = 0; x < NUM_THREADS; x++) {
        pthread_create(&threads[x], NULL, thread_func, (void*) &x);
    }

    for (x = 0; x < NUM_THREADS; x++) {
        pthread_join(threads[x], NULL);
    }

    for (x = 0; x < WIDTH; x++) {
        printf("%d ", weather[HEIGHT - 1][x]);
    }

    return 0;
}