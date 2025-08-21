//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <openssl/sha.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define NUM_THREADS 5

typedef struct {
    char input[BUFFER_SIZE];
    unsigned char output[SHA256_DIGEST_LENGTH];
} HashData;

void* compute_hash(void* arg) {
    HashData* data = (HashData*)arg;

    SHA256((unsigned char*)data->input, strlen(data->input), data->output);
    
    pthread_exit(NULL);
}

void print_hash(unsigned char* hash) {
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    pthread_t threads[NUM_THREADS];
    HashData hashData[NUM_THREADS];
    int threadCount = 0;

    while (threadCount < NUM_THREADS) {
        printf("Enter a string to hash (or type 'exit' to quit): ");
        fgets(hashData[threadCount].input, BUFFER_SIZE, stdin);
        
        // Remove the newline character
        size_t len = strlen(hashData[threadCount].input);
        if (len > 0 && hashData[threadCount].input[len - 1] == '\n') {
            hashData[threadCount].input[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(hashData[threadCount].input, "exit") == 0) {
            break;
        }

        // Create a new thread to compute the hash
        if (pthread_create(&threads[threadCount], NULL, compute_hash, (void*)&hashData[threadCount])) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }

        threadCount++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < threadCount; i++) {
        pthread_join(threads[i], NULL);
        printf("Hash of '%s': ", hashData[i].input);
        print_hash(hashData[i].output);
    }

    return 0;
}