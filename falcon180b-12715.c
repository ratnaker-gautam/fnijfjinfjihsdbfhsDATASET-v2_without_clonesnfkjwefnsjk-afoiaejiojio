//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 10000
#define NUM_THREADS 4
#define NUM_ITERATIONS 10000000

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    int sum = 0;
    for (int i = start; i <= end; i++) {
        sum += i;
    }

    printf("Thread %d computed sum = %d\n", id, sum);

    return NULL;
}

int main() {
    int num_threads = NUM_THREADS;
    pthread_t threads[num_threads];
    thread_data_t data[num_threads];

    srand(time(NULL));
    int *array = (int *) malloc(MAX_SIZE * sizeof(int));

    for (int i = 0; i < MAX_SIZE; i++) {
        array[i] = rand() % 100;
    }

    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start = i * MAX_SIZE / num_threads;
        data[i].end = (i + 1) * MAX_SIZE / num_threads;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(array);

    return 0;
}