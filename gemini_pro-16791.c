//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

// Shared memory region
#define SHARED_MEM_SIZE 4096
uint8_t shared_mem[SHARED_MEM_SIZE];

// Producer thread
void *producer(void *args) {
    uint64_t *counter = (uint64_t *)args;

    while (1) {
        // Acquire lock
        while (__sync_lock_test_and_set(&shared_mem[0], 1));

        // Update shared memory
        (*counter)++;
        printf("Producer updated counter to %" PRIu64 "\n", *counter);

        // Release lock
        __sync_lock_release(&shared_mem[0]);
    }

    return NULL;
}

// Consumer thread
void *consumer(void *args) {
    uint64_t *counter = (uint64_t *)args;

    while (1) {
        // Acquire lock
        while (__sync_lock_test_and_set(&shared_mem[0], 1));

        // Read shared memory
        printf("Consumer read counter: %" PRIu64 "\n", *counter);

        // Release lock
        __sync_lock_release(&shared_mem[0]);
    }

    return NULL;
}

int main() {
    // Create threads
    pthread_t producer_thread;
    pthread_t consumer_thread;

    // Initialize shared counter
    uint64_t counter = 0;

    // Create producer and consumer threads
    pthread_create(&producer_thread, NULL, producer, &counter);
    pthread_create(&consumer_thread, NULL, consumer, &counter);

    // Join threads
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    return 0;
}