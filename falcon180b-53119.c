//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

#define MAX_NUM_THREADS 8
#define MAX_NUM_DATA 1000000

typedef struct {
    int id;
    int start;
    int end;
    int sum;
} thread_data;

void* thread_function(void* arg);

int main() {
    int num_threads = 4;
    int num_data = 500000;
    thread_data* thread_data_array = malloc(num_threads * sizeof(thread_data));
    srand(time(NULL));

    for (int i = 0; i < num_threads; i++) {
        thread_data_array[i].id = i;
        thread_data_array[i].start = i * num_data / num_threads;
        thread_data_array[i].end = (i + 1) * num_data / num_threads;
        thread_data_array[i].sum = 0;
    }

    pthread_t thread_array[MAX_NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&thread_array[i], NULL, thread_function, &thread_data_array[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(thread_array[i], NULL);
    }

    printf("Total sum: %d\n", thread_data_array[0].sum);

    return 0;
}

void* thread_function(void* arg) {
    thread_data* thread_data = arg;
    int start = thread_data->start;
    int end = thread_data->end;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += rand() % 10;
    }

    thread_data->sum = sum;

    return NULL;
}