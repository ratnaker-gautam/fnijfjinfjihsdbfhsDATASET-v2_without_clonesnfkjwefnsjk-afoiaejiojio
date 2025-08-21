//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <openssl/sha.h>

#define NUM_THREADS 4
#define MAX_INPUT_SIZE 256

typedef struct {
    char input[MAX_INPUT_SIZE];
    unsigned char hash[SHA256_DIGEST_LENGTH];
} ThreadData;

void *calculate_hash(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    
    SHA256((unsigned char *)data->input, strlen(data->input), data->hash);
    
    pthread_exit(NULL);
}

void print_hash(unsigned char hash[]) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    char *inputs[NUM_THREADS] = {
        "Hello, World!",
        "Multithreading in C",
        "Cryptographic Hash Functions",
        "OpenSSL Example"
    };

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        strncpy(thread_data[i].input, inputs[i], MAX_INPUT_SIZE);
    }

    // Create threads to compute hashes
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, calculate_hash, (void *)&thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Join threads and print hashes
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Hash of \"%s\": ", thread_data[i].input);
        print_hash(thread_data[i].hash);
    }

    return 0;
}