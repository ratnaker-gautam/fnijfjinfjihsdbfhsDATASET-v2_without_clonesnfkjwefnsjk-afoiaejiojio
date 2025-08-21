//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ARRAY_SIZE 1000
#define THREAD_COUNT 4

typedef struct {
    int *array;
    int start;
    int end;
    long long result;
} ThreadData;

void* sum_array(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    data->result = 0;
    for (int i = data->start; i < data->end; i++) {
        data->result += data->array[i];
    }
    return NULL;
}

int main() {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i + 1; // Fill array with values 1 to 1000
    }

    pthread_t threads[THREAD_COUNT];
    ThreadData threadData[THREAD_COUNT];

    int chunk_size = ARRAY_SIZE / THREAD_COUNT;
    
    for (int i = 0; i < THREAD_COUNT; i++) {
        threadData[i].array = array;
        threadData[i].start = i * chunk_size;
        threadData[i].end = (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, sum_array, &threadData[i]);
    }

    long long total_sum = 0;
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
        total_sum += threadData[i].result;
    }

    printf("Total Sum: %lld\n", total_sum);

    free(array);
    return EXIT_SUCCESS;
}