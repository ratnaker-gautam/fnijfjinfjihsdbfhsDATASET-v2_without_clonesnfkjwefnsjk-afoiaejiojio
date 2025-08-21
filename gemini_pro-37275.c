//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    int *array;
    size_t size;
    int target;
    int *result;
} search_args;

void *search(void *args) {
    search_args *arguments = (search_args *)args;
    int *array = arguments->array;
    size_t size = arguments->size;
    int target = arguments->target;
    int *result = arguments->result;

    for (size_t i = 0; i < size; i++) {
        if (array[i] == target) {
            *result = i;
            return NULL;
        }
    }

    *result = -1;
    return NULL;
}

int main() {
    int array[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    size_t size = sizeof(array) / sizeof(array[0]);
    int target = 13;

    int result = -1;
    pthread_t threads[NUM_THREADS];
    search_args arguments[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        arguments[i].array = array;
        arguments[i].size = size;
        arguments[i].target = target;
        arguments[i].result = &result;

        pthread_create(&threads[i], NULL, search, &arguments[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    if (result != -1) {
        printf("Target found at index %d\n", result);
    } else {
        printf("Target not found\n");
    }

    return 0;
}