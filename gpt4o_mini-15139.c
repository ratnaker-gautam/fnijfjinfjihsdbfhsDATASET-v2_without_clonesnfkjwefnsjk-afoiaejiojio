//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define ARRAY_SIZE 100
#define NUM_THREADS 4

typedef struct {
    int *array;
    int target;
    int start;
    int end;
    int found;
} ThreadData;

void* linear_search(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    for(int i = data->start; i < data->end; i++) {
        if(data->array[i] == data->target) {
            data->found = 1;
            printf("Thread %ld found the target %d at index %d.\n", pthread_self(), data->target, i);
            return NULL;
        }
    }
    return NULL;
}

int main() {
    int array[ARRAY_SIZE];
    int target, found = 0;
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    // Initialize the array with random numbers from 1 to 100
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100 + 1;
    }

    printf("Generated array:\n");
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Input target to search
    printf("Enter a target number to search for (1-100): ");
    scanf("%d", &target);

    // divide the array into segments for each thread
    int segment_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads and pass the respective data
    for(int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].target = target;
        thread_data[i].start = i * segment_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * segment_size;
        thread_data[i].found = 0;

        pthread_create(&threads[i], NULL, linear_search, &thread_data[i]);
    }

    // Join threads and check if the target was found
    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        if(thread_data[i].found) {
            found = 1;
        }
    }

    if (!found) {
        printf("Target %d not found in the array.\n", target);
    }

    return 0;
}