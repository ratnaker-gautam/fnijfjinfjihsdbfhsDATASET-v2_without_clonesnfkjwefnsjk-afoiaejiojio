//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4
#define CHUNK_SIZE 1024

typedef struct {
    char data[CHUNK_SIZE];
    int start_index;
} chunk_t;

void *hash_thread(void *arg) {
    chunk_t *chunk = (chunk_t *) arg;
    int index = chunk->start_index;
    char *data = chunk->data;
    unsigned int hash = 0;

    // Hash the chunk of data
    for (int i = 0; i < CHUNK_SIZE; i++) {
        hash += (unsigned int) data[i];
    }

    // Print the hash value
    printf("Thread %d calculated hash for chunk %d: %u\n", index, index, hash);

    return NULL;
}

int main() {
    char *data = "This is the data to be hashed";
    int data_size = strlen(data);
    chunk_t chunks[NUM_THREADS];

    // Divide the data into chunks
    int chunk_size = data_size / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        chunks[i].start_index = i;
        strncpy(chunks[i].data, data + i * chunk_size, chunk_size);
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    int rc;
    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, hash_thread, &chunks[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}