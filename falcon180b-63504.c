//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10

// Structure for passing data between threads
typedef struct {
    char *key;
    int value;
} ThreadData;

// Function for each thread to execute
void *thread_function(void *param) {
    ThreadData *data = (ThreadData *) param;

    // Perform some operation on the data
    int result = data->value * 2;

    // Print the result
    printf("Thread %d processed key '%s' and got result %d\n",
           pthread_self(), data->key, result);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    // Initialize random keys and values
    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].key = (char *) malloc(10 * sizeof(char));
        sprintf(data[i].key, "key_%d", i);
        data[i].value = rand() % 100;
    }

    // Create threads and pass data to them
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}