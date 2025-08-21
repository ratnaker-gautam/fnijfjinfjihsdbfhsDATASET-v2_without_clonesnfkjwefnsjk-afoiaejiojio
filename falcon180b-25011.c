//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_POINTS 1000000

struct Point {
    int x;
    int y;
};

struct ThreadData {
    int thread_id;
    struct Point *points;
};

void *thread_func(void *arg) {
    struct ThreadData *data = (struct ThreadData *) arg;
    int thread_id = data->thread_id;
    struct Point *points = data->points;

    int start_index = thread_id * NUM_POINTS / NUM_THREADS;
    int end_index = (thread_id + 1) * NUM_POINTS / NUM_THREADS;

    int sum_x = 0;
    int sum_y = 0;

    for (int i = start_index; i < end_index; i++) {
        sum_x += points[i].x;
        sum_y += points[i].y;
    }

    printf("Thread %d computed sum_x = %d, sum_y = %d\n", thread_id, sum_x, sum_y);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct Point points[NUM_POINTS];
    struct ThreadData thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].x = i;
        points[i].y = i;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].points = points;

        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}