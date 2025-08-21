//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_READERS 5
#define NUM_WRITERS 5

pthread_mutex_t lock;
pthread_rwlock_t rwlock;

int shared_value = 0; // Simulated Database Value

void* read_from_db(void* arg) {
    int reader_id = *((int*)arg);
    while (1) {
        pthread_rwlock_rdlock(&rwlock); // Acquire read lock
        printf("Reader %d: Current shared value = %d\n", reader_id, shared_value);
        pthread_rwlock_unlock(&rwlock); // Release read lock
        
        sleep(rand() % 3 + 1); // Sleep for a random time
    }
    return NULL;
}

void* write_to_db(void* arg) {
    int writer_id = *((int*)arg);
    while (1) {
        pthread_rwlock_wrlock(&rwlock); // Acquire write lock
        shared_value = rand() % 100; // Update shared value with a random number
        printf("Writer %d: Updated shared value to %d\n", writer_id, shared_value);
        pthread_rwlock_unlock(&rwlock); // Release write lock
        
        sleep(rand() % 4 + 1); // Sleep for a random time
    }
    return NULL;
}

int main() {
    pthread_t readers[NUM_READERS], writers[NUM_WRITERS];
    int reader_ids[NUM_READERS];
    int writer_ids[NUM_WRITERS];

    srand(time(NULL)); // Seed random number generator

    // Initialize the reader-writer lock
    pthread_rwlock_init(&rwlock, NULL);
    
    // Create reader threads
    for (int i = 0; i < NUM_READERS; i++) {
        reader_ids[i] = i + 1;
        if (pthread_create(&readers[i], NULL, read_from_db, &reader_ids[i]) != 0) {
            perror("Failed to create reader thread");
            exit(1);
        }
    }

    // Create writer threads
    for (int i = 0; i < NUM_WRITERS; i++) {
        writer_ids[i] = i + 1;
        if (pthread_create(&writers[i], NULL, write_to_db, &writer_ids[i]) != 0) {
            perror("Failed to create writer thread");
            exit(1);
        }
    }

    // Join threads (this code won't actually be reached due to the infinite loops in threads)
    for (int i = 0; i < NUM_READERS; i++) {
        pthread_join(readers[i], NULL);
    }
    for (int i = 0; i < NUM_WRITERS; i++) {
        pthread_join(writers[i], NULL);
    }
    
    // Destroy the reader-writer lock
    pthread_rwlock_destroy(&rwlock);
    
    return 0;
}