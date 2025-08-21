//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 1024
#define THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *runner(void *arg) {
    thread_data *data = (thread_data *) arg;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    for (int i = start; i < end; i++) {
        double x = (double) i / SIZE;
        double y = sin(2 * M_PI * x);
        printf("%d: %f\n", id, y);
    }

    return NULL;
}

int main() {
    pthread_t threads[THREADS];
    thread_data data[THREADS];

    srand(time(0));

    for (int i = 0; i < THREADS; i++) {
        data[i].id = i;
        data[i].start = i * SIZE / THREADS;
        data[i].end = (i + 1) * SIZE / THREADS;
    }

    for (int i = 0; i < THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}