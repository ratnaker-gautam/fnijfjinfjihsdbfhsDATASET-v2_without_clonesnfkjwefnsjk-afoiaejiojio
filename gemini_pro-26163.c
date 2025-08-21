//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: energetic
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_THREADS 8

typedef struct {
    int id;
    int *array;
    int size;
    int sum;
} thread_data_t;

void *sum_array(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;

    int start = thread_data->id * (thread_data->size / NUM_THREADS);
    int end = (thread_data->id + 1) * (thread_data->size / NUM_THREADS);

    for (int i = start; i < end; i++) {
        thread_data->sum += thread_data->array[i];
    }

    return NULL;
}

int main() {
    int array[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size = sizeof(array) / sizeof(array[0]);

    thread_data_t thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].array = array;
        thread_data[i].size = size;
        thread_data[i].sum = 0;
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_array, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += thread_data[i].sum;
    }

    printf("The sum of the array is: %d\n", total_sum);

    return 0;
}