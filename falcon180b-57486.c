//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to control access to shared resource
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to signal when resource is available
pthread_cond_t cv = PTHREAD_COND_INITIALIZER;

// Shared resource
int resource = 0;

// Function to acquire the resource
void acquire(int id) {
    printf("Thread %d attempting to acquire resource\n", id);
    pthread_mutex_lock(&lock);
    while (resource == 0) {
        printf("Thread %d waiting for resource\n", id);
        pthread_cond_wait(&cv, &lock);
    }
    resource = 1;
    printf("Thread %d acquired resource\n", id);
    pthread_mutex_unlock(&lock);
}

// Function to release the resource
void release(int id) {
    printf("Thread %d releasing resource\n", id);
    pthread_mutex_lock(&lock);
    resource = 0;
    printf("Thread %d released resource\n", id);
    pthread_cond_signal(&cv);
    pthread_mutex_unlock(&lock);
}

int main() {
    int i;
    pthread_t threads[10];

    // Create 10 threads
    for (i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, (void *)acquire, (void *)i);
    }

    // Wait for all threads to finish
    for (i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}