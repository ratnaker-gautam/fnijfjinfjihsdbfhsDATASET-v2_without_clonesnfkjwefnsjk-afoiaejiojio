//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_NUM_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = data->start; i < data->end; i++) {
        printf("%d\n", i);
    }

    return NULL;
}

int main() {
    int num_threads = 1;
    int i;
    int *data;
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t thread_data[MAX_NUM_THREADS];

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads > MAX_NUM_THREADS) {
        printf("Error: too many threads\n");
        return 1;
    }

    data = (int *) malloc(MAX_SIZE * sizeof(int));

    if (data == NULL) {
        printf("Error: memory allocation failed\n");
        return 1;
    }

    for (i = 0; i < MAX_SIZE; i++) {
        data[i] = i;
    }

    for (i = 0; i < num_threads; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].start = i * MAX_SIZE / num_threads;
        thread_data[i].end = (i + 1) * MAX_SIZE / num_threads;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(data);

    return 0;
}