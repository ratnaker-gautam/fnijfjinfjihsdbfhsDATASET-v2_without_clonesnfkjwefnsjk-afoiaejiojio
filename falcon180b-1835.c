//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEAP_SIZE 1000000 // size of the heap
#define NUM_THREADS 4 // number of threads

typedef struct {
    int id;
    int* data;
    int start;
    int end;
} thread_data;

void* thread_func(void* arg) {
    thread_data* data = (thread_data*) arg;
    int i;

    for (i = data->start; i <= data->end; i++) {
        data->data[i] = i;
    }

    return NULL;
}

int main() {
    int i;
    int* heap;
    thread_data threads[NUM_THREADS];
    pthread_t thread_ids[NUM_THREADS];

    // allocate memory for the heap
    heap = (int*) malloc(HEAP_SIZE * sizeof(int));
    if (heap == NULL) {
        printf("Error: could not allocate memory for heap\n");
        exit(1);
    }

    // initialize the heap
    for (i = 0; i < HEAP_SIZE; i++) {
        heap[i] = 0;
    }

    // create threads
    for (i = 0; i < NUM_THREADS; i++) {
        threads[i].id = i + 1;
        threads[i].data = heap;
        threads[i].start = i * HEAP_SIZE / NUM_THREADS;
        threads[i].end = (i + 1) * HEAP_SIZE / NUM_THREADS - 1;
    }

    // start threads
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&thread_ids[i], NULL, thread_func, &threads[i])!= 0) {
            printf("Error: could not create thread %d\n", threads[i].id);
            exit(1);
        }
    }

    // join threads
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(thread_ids[i], NULL)!= 0) {
            printf("Error: could not join thread %d\n", threads[i].id);
            exit(1);
        }
    }

    // print heap
    printf("Heap:\n");
    for (i = 0; i < HEAP_SIZE; i++) {
        printf("%d ", heap[i]);
    }
    printf("\n");

    // free memory
    free(heap);

    return 0;
}