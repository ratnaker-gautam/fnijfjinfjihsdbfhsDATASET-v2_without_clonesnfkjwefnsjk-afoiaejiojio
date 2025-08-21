//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N_THREADS 5
#define BUFFER_SIZE 10

typedef struct {
    int buffer[BUFFER_SIZE];
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t full;
    pthread_cond_t empty;
} SharedBuffer;

SharedBuffer sharedBuffer;

void initBuffer(SharedBuffer* sb) {
    sb->count = 0;
    pthread_mutex_init(&sb->mutex, NULL);
    pthread_cond_init(&sb->full, NULL);
    pthread_cond_init(&sb->empty, NULL);
}

void* producer(void* arg) {
    for (int i = 0; i < 20; i++) {
        pthread_mutex_lock(&sharedBuffer.mutex);
        
        while (sharedBuffer.count == BUFFER_SIZE) {
            pthread_cond_wait(&sharedBuffer.empty, &sharedBuffer.mutex);
        }

        sharedBuffer.buffer[sharedBuffer.count] = i;
        printf("Produced: %d\n", i);
        sharedBuffer.count++;
        
        pthread_cond_signal(&sharedBuffer.full);
        pthread_mutex_unlock(&sharedBuffer.mutex);
        sleep(rand() % 2); // Simulate variable production time
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < 20; i++) {
        pthread_mutex_lock(&sharedBuffer.mutex);
        
        while (sharedBuffer.count == 0) {
            pthread_cond_wait(&sharedBuffer.full, &sharedBuffer.mutex);
        }

        int item = sharedBuffer.buffer[sharedBuffer.count - 1];
        sharedBuffer.count--;
        printf("Consumed: %d\n", item);
        
        pthread_cond_signal(&sharedBuffer.empty);
        pthread_mutex_unlock(&sharedBuffer.mutex);
        sleep(rand() % 3); // Simulate variable consumption time
    }
    return NULL;
}

int main() {
    pthread_t producers[N_THREADS];
    pthread_t consumers[N_THREADS];
    
    initBuffer(&sharedBuffer);
    
    // Create producer threads
    for (int i = 0; i < N_THREADS; i++) {
        pthread_create(&producers[i], NULL, producer, NULL);
    }

    // Create consumer threads
    for (int i = 0; i < N_THREADS; i++) {
        pthread_create(&consumers[i], NULL, consumer, NULL);
    }

    // Wait for all producer threads to finish
    for (int i = 0; i < N_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for all consumer threads to finish
    for (int i = 0; i < N_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }
    
    // Cleanup
    pthread_mutex_destroy(&sharedBuffer.mutex);
    pthread_cond_destroy(&sharedBuffer.full);
    pthread_cond_destroy(&sharedBuffer.empty);

    return 0;
}