//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STRING_LEN 100

// Mutex for thread synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// String to be manipulated by threads
char string[STRING_LEN] = "Hello, world!";

// Function to be executed by each thread
void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    char *ptr = string;

    // Lock mutex before manipulating string
    pthread_mutex_lock(&mutex);

    // Manipulate string based on thread ID
    for (int i = 0; i < STRING_LEN; i++) {
        if (i % NUM_THREADS == thread_id) {
            *ptr = toupper(*ptr);
        }
        ptr++;
    }

    // Unlock mutex after manipulating string
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {0, 1, 2, 3, 4};

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print manipulated string
    printf("Manipulated string: %s\n", string);

    return 0;
}