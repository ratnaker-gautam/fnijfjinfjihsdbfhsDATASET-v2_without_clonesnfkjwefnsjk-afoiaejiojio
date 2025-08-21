//Falcon2-11B DATASET v1.0 Category: Cryptographic hash function ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>

// Define the hash function
unsigned long hash(const char* input) {
    unsigned long hash = 5381;
    int c;

    while ((c = *input++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash;
}

// Define the message to be hashed
const char* message = "This is a secret message";

// Define the number of threads to use
#define NUM_THREADS 4

// Function to hash the message using multiple threads
void* hash_thread(void* arg) {
    unsigned long start_index = (unsigned long)arg;
    unsigned long end_index = start_index + (NUM_THREADS - 1);
    unsigned long i;

    for (i = start_index; i <= end_index; i++) {
        char thread_msg[strlen(message)];
        memcpy(thread_msg, message, strlen(message));
        strncpy(thread_msg + strlen(message), " ", 1);
        strncpy(thread_msg + strlen(message) + 1, "thread", 7);
        thread_msg[strlen(message) + strlen(thread_msg) + 1] = '\0';

        printf("Thread %ld: %s\n", i, thread_msg);
        printf("Hash: %lu\n", hash(thread_msg));
    }

    return NULL;
}

// Function to run the hash threads
void run_hash_threads() {
    pthread_t threads[NUM_THREADS];
    unsigned long start_index = 0;
    unsigned long end_index = NUM_THREADS - 1;
    unsigned long i;

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, hash_thread, (void*)start_index);
        start_index = end_index;
        end_index++;
    }

    // Wait for all threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

// Main function
int main() {
    // Run the hash threads
    run_hash_threads();

    return 0;
}