//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DATA_SIZE 1000000
#define MAX_THREADS 8
#define NUM_ITERATIONS 1000

typedef struct {
    int id;
    float *data;
    int start;
    int end;
} thread_data;

void *thread_function(void *param) {
    thread_data *data = param;
    int i;
    for (i = data->start; i < data->end; i++) {
        data->data[i] += 1.0;
    }
    return NULL;
}

int main() {
    int i;
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];
    int data_size = MAX_DATA_SIZE;
    float *data_array = malloc(data_size * sizeof(float));
    if (data_array == NULL) {
        printf("Error: Could not allocate memory for data array.\n");
        exit(1);
    }
    srand(time(NULL));
    for (i = 0; i < data_size; i++) {
        data_array[i] = rand() % 100;
    }
    int chunk_size = data_size / num_threads;
    for (i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].data = data_array;
        data[i].start = i * chunk_size;
        data[i].end = (i == num_threads - 1)? data_size : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    free(data_array);
    return 0;
}