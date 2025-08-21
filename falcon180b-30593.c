//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_POINTS 1000

struct point {
    int x;
    int y;
};

struct thread_data {
    int start;
    int end;
    struct point *points;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int start = data->start;
    int end = data->end;
    struct point *points = data->points;

    for (int i = start; i < end; i++) {
        points[i].x = i;
        points[i].y = i * 2;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct point points[NUM_POINTS];
    struct thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].x = 0;
        points[i].y = 0;
    }

    int chunk_size = NUM_POINTS / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].start = i * chunk_size;
        data[i].end = (i == NUM_THREADS - 1)? NUM_POINTS - 1 : (i + 1) * chunk_size - 1;
        data[i].points = points;

        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_POINTS; i++) {
        printf("(%d, %d)\n", points[i].x, points[i].y);
    }

    return 0;
}