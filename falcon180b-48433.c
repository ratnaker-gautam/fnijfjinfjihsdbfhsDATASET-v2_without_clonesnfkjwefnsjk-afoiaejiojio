//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 16
#define MAX_ITERATIONS 1000

#define PI 3.14159265358979323846

typedef struct {
    int id;
    int start_index;
    int end_index;
    double *data;
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i;
    for (i = data->start_index; i < data->end_index; i++) {
        data->data[i] = sin(data->data[i] * PI);
    }
    return NULL;
}

int main() {
    double *data;
    int i;
    clock_t start_time, end_time;

    srand(time(NULL));

    data = (double *) malloc(MAX_SIZE * sizeof(double));
    if (data == NULL) {
        printf("Error: Failed to allocate memory\n");
        exit(1);
    }

    for (i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 1000;
    }

    start_time = clock();
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];
    int thread_count = 0;

    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].start_index = i * MAX_SIZE / MAX_THREADS;
        thread_data[i].end_index = (i + 1) * MAX_SIZE / MAX_THREADS;
        thread_data[i].data = data;
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
        thread_count++;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    end_time = clock();
    printf("Elapsed time: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    free(data);

    return 0;
}