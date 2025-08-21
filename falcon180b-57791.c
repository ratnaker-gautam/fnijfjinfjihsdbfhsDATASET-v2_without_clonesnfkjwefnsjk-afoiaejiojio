//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

typedef struct {
    int id;
    int *data;
    int start;
    int end;
} thread_data_t;

void *runner(void *param) {
    thread_data_t *data = param;

    for (int i = data->start; i < data->end; i++) {
        data->data[i] += data->id;
    }

    return NULL;
}

int main() {
    int data[100];
    for (int i = 0; i < 100; i++) {
        data[i] = i;
    }

    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].data = data;
        thread_data[i].start = i * (100 / NUM_THREADS);
        thread_data[i].end = (i + 1) * (100 / NUM_THREADS) - 1;

        pthread_create(&threads[i], NULL, runner, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < 100; i++) {
        printf("%d ", data[i]);
    }

    return 0;
}