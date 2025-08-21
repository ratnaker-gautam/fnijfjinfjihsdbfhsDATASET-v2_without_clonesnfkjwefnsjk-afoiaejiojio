//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define BLOCK_SIZE 16
#define NUM_THREADS 4

// Simple XOR encryption for demonstration purposes
void xor_encrypt_decrypt(char *data, const char *key, size_t data_size) {
    for (size_t i = 0; i < data_size; i++) {
        data[i] ^= key[i % BLOCK_SIZE];
    }
}

typedef struct {
    char *data;
    size_t size;
    char *key;
    int thread_id;
} ThreadArg;

void *worker_thread(void *arg) {
    ThreadArg *thread_arg = (ThreadArg *)arg;

    printf("Thread %d: Starting encryption/decryption...\n", thread_arg->thread_id);
    
    // Encrypt/decrypt the data using XOR
    xor_encrypt_decrypt(thread_arg->data, thread_arg->key, thread_arg->size);

    printf("Thread %d: Completed encryption/decryption.\n", thread_arg->thread_id);
    return NULL;
}

void print_data(const char *message, const char *data, size_t size) {
    printf("%s: ", message);
    for (size_t i = 0; i < size; i++) {
        printf("%02X ", (unsigned char)data[i]);
    }
    printf("\n");
}

int main() {
    const char *key = "mysecretkey12345"; // Key for XOR encryption
    const size_t data_size = 64; // Total size of data to encrypt
    char *data = malloc(data_size);
    if (data == NULL) {
        perror("Failed to allocate memory for data");
        return 1;
    }

    // Fill data with some sample content
    for (size_t i = 0; i < data_size; i++) {
        data[i] = (char)(i + 1); // Using data 1 to 64
    }

    size_t block_size = data_size / NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    ThreadArg thread_args[NUM_THREADS];

    // Print original data
    print_data("Original data", data, data_size);

    // Create threads for encryption
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i].data = data + (i * block_size);
        thread_args[i].size = (i == NUM_THREADS - 1) ? (data_size - (i * block_size)) : block_size;
        thread_args[i].key = (char*)key;
        thread_args[i].thread_id = i;

        pthread_create(&threads[i], NULL, worker_thread, &thread_args[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print encrypted data
    print_data("Encrypted data", data, data_size);

    // Create threads for decryption
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, worker_thread, &thread_args[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print decrypted data
    print_data("Decrypted data", data, data_size);

    // Free allocated memory
    free(data);
    return 0;
}