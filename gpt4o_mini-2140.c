//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ARRAY_SIZE 100000
#define NUM_THREADS 4

typedef struct {
    int *array;
    int target;
    int start;
    int end;
    int found;
} ThreadData;

void *search(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    data->found = 0;
    
    for (int i = data->start; i < data->end; i++) {
        if (data->array[i] == data->target) {
            data->found = 1;
            printf("Target %d found by thread %lu at index %d\n", data->target, pthread_self(), i);
            break;  // Exit if found
        }
    }
    
    pthread_exit(NULL);
}

int main() {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Fill the array with values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i;  // Can change to any pattern
    }

    int target;
    printf("Enter the target number to search for: ");
    scanf("%d", &target);

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];

    int segment_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads to search in the array
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].array = array;
        threadData[i].target = target;
        threadData[i].start = i * segment_size;
        threadData[i].end = (i + 1) * segment_size;
        threadData[i].found = 0;

        pthread_create(&threads[i], NULL, search, (void *)&threadData[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Check if any thread found the target
    int found = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        if (threadData[i].found) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Target %d not found in the array\n", target);
    }

    free(array);
    return EXIT_SUCCESS;
}