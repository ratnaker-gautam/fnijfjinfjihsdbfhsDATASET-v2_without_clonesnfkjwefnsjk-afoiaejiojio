//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4

// A structure to hold the data that will be passed to each thread
struct thread_data {
    int *array;
    int size;
    int start;
    int end;
};

// A function that will be executed by each thread
void *bitwise_and(void *data) {
    struct thread_data *tdata = (struct thread_data *)data;

    // Perform bitwise AND operation on the assigned portion of the array
    for (int i = tdata->start; i < tdata->end; i++) {
        tdata->array[i] &= 0x0F;
    }

    // Free the memory allocated for the thread data
    free(tdata);

    return NULL;
}

int main() {
    int array[100];
    for (int i = 0; i < 100; i++) {
        array[i] = rand() % 256;
    }

    // Create an array of thread data structures
    struct thread_data tdata[NUM_THREADS];

    // Divide the array into chunks and assign them to the threads
    int chunk_size = 100 / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        tdata[i].array = array;
        tdata[i].size = 100;
        tdata[i].start = i * chunk_size;
        tdata[i].end = (i + 1) * chunk_size;
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, bitwise_and, &tdata[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the modified array
    for (int i = 0; i < 100; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}