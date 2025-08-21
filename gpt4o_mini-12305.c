//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_THREADS 10
#define MSG_LEN 256

typedef struct {
    char message[MSG_LEN];
    int id;
} ThreadData;

pthread_mutex_t lock;
pthread_barrier_t barrier;
ThreadData threadData[MAX_THREADS];

void *threadFunction(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    
    // Wait for all threads at the barrier
    pthread_barrier_wait(&barrier);
    
    // Acquire lock for critical section
    pthread_mutex_lock(&lock);
    snprintf(data->message, MSG_LEN, "Thread %d says hello!", data->id);
    printf("%s\n", data->message);
    pthread_mutex_unlock(&lock);
    
    // Simulate some work
    usleep((rand() % 200) * 1000);
    
    // Re-enter critical section
    pthread_mutex_lock(&lock);
    snprintf(data->message, MSG_LEN, "Thread %d is done!", data->id);
    printf("%s\n", data->message);
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    pthread_mutex_init(&lock, NULL);
    pthread_barrier_init(&barrier, NULL, MAX_THREADS);
    
    // Initialize thread data
    for (int i = 0; i < MAX_THREADS; i++) {
        threadData[i].id = i + 1;
        snprintf(threadData[i].message, MSG_LEN, "Initial message for thread %d", threadData[i].id);
        pthread_create(&threads[i], NULL, threadFunction, (void *)&threadData[i]);
    }
    
    // Join all threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Clean up
    pthread_mutex_destroy(&lock);
    pthread_barrier_destroy(&barrier);
    
    return 0;
}