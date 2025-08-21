//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

typedef struct {
    int id;
    int start;
    int end;
    int sum;
} thread_data_t;

void *sum_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    data->sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        data->sum += i;
    }

    printf("Thread %d calculated sum: %d\n", data->id, data->sum);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    int num_threads = 0;
    int total_sums = 0;

    for (int i = 0; i < MAX_THREADS && num_threads < MAX_THREADS; i++) {
        int start = (i * 100) + 1;
        int end = start + 99;

        data[num_threads].id = i + 1;
        data[num_threads].start = start;
        data[num_threads].end = end;
        data[num_threads].sum = 0;

        pthread_create(&threads[num_threads], NULL, sum_thread, &data[num_threads]);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total sum: %d\n", total_sums);

    return 0;
}