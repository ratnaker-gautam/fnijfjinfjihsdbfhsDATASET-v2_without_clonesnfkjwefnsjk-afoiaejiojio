//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <openssl/sha.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 256

typedef struct {
    char input[BUFFER_SIZE];
    unsigned char output[SHA256_DIGEST_LENGTH];
} HashData;

void* compute_hash(void* arg) {
    HashData* data = (HashData*)arg;
    SHA256((unsigned char*)data->input, strlen(data->input), data->output);
    pthread_exit(NULL);
}

void print_hash(unsigned char hash[SHA256_DIGEST_LENGTH]) {
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    pthread_t threads[NUM_THREADS];
    HashData hash_data[NUM_THREADS];
    
    // Example strings to hash
    char* inputs[NUM_THREADS] = {
        "Hello, World!",
        "OpenSSL is a robust library.",
        "Cryptographic hash functions are essential.",
        "Multi-threading can improve performance.",
        "C programming is quite powerful."
    };

    // Initialize threads to compute hashes
    for (int i = 0; i < NUM_THREADS; i++) {
        strncpy(hash_data[i].input, inputs[i], BUFFER_SIZE - 1);
        hash_data[i].input[BUFFER_SIZE - 1] = '\0'; // Ensure null termination

        if (pthread_create(&threads[i], NULL, compute_hash, (void*)&hash_data[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Wait for threads to finish and print their hashes
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Hash of \"%s\": ", hash_data[i].input);
        print_hash(hash_data[i].output);
    }

    return 0;
}