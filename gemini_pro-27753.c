//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of elements in the array
#define MAX_ARRAY_SIZE 100

// Define the maximum number of threads
#define MAX_THREADS 4

// Define the structure of a thread argument
typedef struct {
    int *array;         // Pointer to the array to be searched
    int size;           // Size of the array
    int value;          // Value to be searched for
    int *found;         // Pointer to the flag indicating if the value was found
    int start;          // Starting index of the subarray to be searched by the thread
    int end;            // Ending index of the subarray to be searched by the thread
} thread_arg;

// Define the function to be executed by each thread
void *search_thread(void *arg) {
    // Get the thread argument
    thread_arg *args = (thread_arg *)arg;

    // Search the subarray for the value
    for (int i = args->start; i < args->end; i++) {
        if (args->array[i] == args->value) {
            *args->found = 1;
            return NULL;
        }
    }

    return NULL;
}

// Define the main function
int main() {
    // Get the array size from the user
    int size;
    printf("Enter the size of the array: ");
    scanf("%d", &size);

    // Create the array
    int *array = (int *)malloc(size * sizeof(int));

    // Get the elements of the array from the user
    printf("Enter the elements of the array: ");
    for (int i = 0; i < size; i++) {
        scanf("%d", &array[i]);
    }

    // Get the value to be searched from the user
    int value;
    printf("Enter the value to be searched for: ");
    scanf("%d", &value);

    // Create the thread argument
    thread_arg args;
    args.array = array;
    args.size = size;
    args.value = value;
    args.found = 0;

    // Create the threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        // Calculate the starting and ending indices of the subarray to be searched by the thread
        args.start = i * (size / MAX_THREADS);
        args.end = (i + 1) * (size / MAX_THREADS);

        // Create the thread
        pthread_create(&threads[i], NULL, search_thread, &args);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Check if the value was found
    if (*args.found) {
        printf("The value was found in the array.\n");
    } else {
        printf("The value was not found in the array.\n");
    }

    // Free the memory allocated for the array
    free(array);

    return 0;
}