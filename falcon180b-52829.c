//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int count;
} thread_data_t;

void *runner(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int count = 0;

    while (count < 10000) {
        data->count++;
        count++;
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i, j, max_threads = 0;
    double start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].count = 0;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
        max_threads++;
    }

    for (i = 0; i < max_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    start_time = clock();
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int sum = 0;
            for (int k = 0; k < SIZE; k++) {
                sum += i * j * k;
            }
        }
    }
    end_time = clock();

    printf("Time taken: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}