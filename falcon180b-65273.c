//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_OPERATIONS 1000000
#define PI 3.14159265358979323846

typedef struct {
    int id;
    double *data;
    int size;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;
    for (i = 0; i < data->size; i++) {
        data->data[i] = sin(data->data[i]);
    }
    return NULL;
}

int main() {
    int i;
    double *data = (double *) malloc(NUM_OPERATIONS * sizeof(double));
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    srand(time(NULL));
    for (i = 0; i < NUM_OPERATIONS; i++) {
        data[i] = rand() % 100;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].data = data;
        thread_data[i].size = NUM_OPERATIONS / NUM_THREADS;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_OPERATIONS; i++) {
        if (data[i]!= sin(data[i])) {
            printf("Error at index %d\n", i);
            exit(1);
        }
    }

    printf("All operations completed successfully!\n");
    return 0;
}