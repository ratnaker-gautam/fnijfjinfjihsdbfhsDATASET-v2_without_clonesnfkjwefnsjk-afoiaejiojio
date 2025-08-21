//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    double *data;
    int size;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;
    for (i = 0; i < data->size; i++) {
        data->data[i] *= 2;
    }
    return NULL;
}

int main() {
    int i, num_threads;
    double *data;
    pthread_t threads[MAX_THREADS];

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    data = (double *) malloc(MAX_SIZE * sizeof(double));
    if (data == NULL) {
        printf("Error: Failed to allocate memory.\n");
        return 1;
    }

    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 100;
    }

    printf("Data before processing:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%f ", data[i]);
    }
    printf("\n");

    thread_data_t threads_data[MAX_THREADS];
    int chunk_size = MAX_SIZE / num_threads;
    for (i = 0; i < num_threads; i++) {
        threads_data[i].id = i;
        threads_data[i].data = data + i * chunk_size;
        threads_data[i].size = chunk_size;
        pthread_create(&threads[i], NULL, thread_func, &threads_data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Data after processing:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%f ", data[i]);
    }
    printf("\n");

    free(data);
    return 0;
}