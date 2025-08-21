//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define BUFFER_SIZE 5
#define PRODUCE_COUNT 20

typedef struct {
    int buffer[BUFFER_SIZE];
    int in;
    int out;
    sem_t empty;    // Semaphore to count empty slots
    sem_t full;     // Semaphore to count filled slots
    pthread_mutex_t mutex; // Mutex for mutual exclusion
} SharedBuffer;

SharedBuffer shared;

void init_shared_buffer() {
    shared.in = 0;
    shared.out = 0;
    sem_init(&shared.empty, 0, BUFFER_SIZE);
    sem_init(&shared.full, 0, 0);
    pthread_mutex_init(&shared.mutex, NULL);
}

void destroy_shared_buffer() {
    sem_destroy(&shared.empty);
    sem_destroy(&shared.full);
    pthread_mutex_destroy(&shared.mutex);
}

void* producer(void* arg) {
    for(int i = 0; i < PRODUCE_COUNT; i++) {
        // Produce an item
        int item = rand() % 100;
        
        // Wait for an empty slot
        sem_wait(&shared.empty);
        
        pthread_mutex_lock(&shared.mutex);
        
        // Add item to buffer
        shared.buffer[shared.in] = item;
        printf("Produced: %d at index %d\n", item, shared.in);
        shared.in = (shared.in + 1) % BUFFER_SIZE;
        
        pthread_mutex_unlock(&shared.mutex);
        
        // Signal that there's a new full slot
        sem_post(&shared.full);
        
        // Simulate production time
        usleep(rand() % 100000);
    }
    return NULL;
}

void* consumer(void* arg) {
    for(int i = 0; i < PRODUCE_COUNT; i++) {
        // Wait for a filled slot
        sem_wait(&shared.full);
        
        pthread_mutex_lock(&shared.mutex);
        
        // Remove item from buffer
        int item = shared.buffer[shared.out];
        printf("Consumed: %d from index %d\n", item, shared.out);
        shared.out = (shared.out + 1) % BUFFER_SIZE;
        
        pthread_mutex_unlock(&shared.mutex);
        
        // Signal that there's a new empty slot
        sem_post(&shared.empty);
        
        // Simulate consumption time
        usleep(rand() % 100000);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    init_shared_buffer();
    
    pthread_t producer_thread, consumer_thread;
    
    // Create producer and consumer threads
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);
    
    // Join threads
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);
    
    destroy_shared_buffer();
    
    return 0;
}