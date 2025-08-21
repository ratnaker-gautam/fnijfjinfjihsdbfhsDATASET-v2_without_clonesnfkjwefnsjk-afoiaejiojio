//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} thread_data;

void *runner(void *param) {
    thread_data *data = param;
    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }
    pthread_exit(0);
}

int main() {
    int size = MAX_SIZE;
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    srand(time(NULL));
    int *array = malloc(sizeof(int) * size);

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    int chunk_size = size / num_threads;
    for (int i = 0; i < num_threads; i++) {
        data[i].start = i * chunk_size;
        data[i].end = (i == num_threads - 1)? size : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;
    for (int i = 0; i < num_threads; i++) {
        total_sum += data[i].end - data[i].start;
    }

    printf("Total sum: %d\n", total_sum);

    free(array);

    return 0;
}