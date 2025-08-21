//Falcon-180B DATASET v1.0 Category: Recursive ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 5

// Structure for passing data to threads
struct v {
    int thread_id;
    int *array;
    int start;
    int end;
};

// Function to be executed by each thread
void *runner(void *param) {
    struct v *data = (struct v *) param;
    int thread_id = data->thread_id;
    int *array = data->array;
    int start = data->start;
    int end = data->end;

    // Print thread ID
    printf("Thread %d started\n", thread_id);

    // Sum elements in the assigned range
    int sum = 0;
    for (int i = start; i <= end; i++) {
        sum += array[i];
    }

    // Print thread ID and the sum
    printf("Thread %d finished with sum: %d\n", thread_id, sum);

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    int array[100];

    // Initialize the array
    for (int i = 0; i < 100; i++) {
        array[i] = i;
    }

    // Create threads
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, runner, (void *) &(struct v) {
           .thread_id = thread_ids[i],
           .array = array,
           .start = i * 10,
           .end = (i + 1) * 10 - 1
        });
    }

    // Join threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}