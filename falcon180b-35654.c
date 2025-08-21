//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_THREADS 8
#define MAX_DATA_SIZE 1000000
#define MAX_ITERATIONS 100

typedef struct {
    int id;
    double *data;
    size_t size;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;
    double *local_data = malloc(data->size * sizeof(double));
    memcpy(local_data, data->data, data->size * sizeof(double));

    double sum = 0.0;
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        for (int j = 0; j < data->size; j++) {
            sum += local_data[j] * local_data[j];
        }
    }

    printf("Thread %d finished with sum: %f\n", id, sum);
    free(local_data);
    return NULL;
}

int main() {
    srand(time(NULL));

    double *data = malloc(MAX_DATA_SIZE * sizeof(double));
    for (int i = 0; i < MAX_DATA_SIZE; i++) {
        data[i] = rand() % 100;
    }

    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].data = data;
        thread_data[i].size = MAX_DATA_SIZE / MAX_THREADS;

        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    free(data);
    return 0;
}