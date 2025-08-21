//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: inquisitive
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

// Mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int counter = 0;

void* thread_func(void* arg) {
    int id = *(int*)arg;
    printf("Thread %d started\n", id);

    // Lock the mutex before accessing shared variable
    pthread_mutex_lock(&mutex);

    // Wait for turn using condition variable
    pthread_cond_wait(&cond, &mutex);

    // Increment counter and print its value
    counter++;
    printf("Thread %d incremented counter to %d\n", id, counter);

    // Signal next thread to take its turn
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[5];
    int ids[5] = {1, 2, 3, 4, 5};

    // Create 5 threads
    for(int i=0; i<5; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Join with each thread
    for(int i=0; i<5; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}