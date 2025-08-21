//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define NUM_THREADS 4
#define NUM_ELEMENTS 1000000
#define MAX_VALUE 10000000

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *runner(void *data) {
    thread_data *tdata = (thread_data *) data;
    int start = tdata->start;
    int end = tdata->end;
    int sum = 0;
    int i;

    for (i = start; i < end; i++) {
        if (i % 2 == 0) {
            sum += i;
        }
    }

    printf("Thread %d computed sum: %d\n", tdata->id, sum);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].start = i * NUM_ELEMENTS / NUM_THREADS;
        data[i].end = (i + 1) * NUM_ELEMENTS / NUM_THREADS;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}