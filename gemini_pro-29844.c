//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

// Define the encryption key
#define KEY "my_secret_key"

// Define the number of threads to use
#define NUM_THREADS 4

// Define the size of the input and output buffers
#define BUF_SIZE 1024

// Define the mutex to protect the input and output buffers
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable to signal when the input buffer is full
pthread_cond_t cond_full = PTHREAD_COND_INITIALIZER;

// Define the condition variable to signal when the output buffer is empty
pthread_cond_t cond_empty = PTHREAD_COND_INITIALIZER;

// Define the input and output buffers
char input_buf[BUF_SIZE];
char output_buf[BUF_SIZE];

// Define the input and output buffer indices
int input_idx = 0;
int output_idx = 0;

// Define the encryption function
void *encrypt(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the input buffer to be full
        while (input_idx == 0) {
            pthread_cond_wait(&cond_full, &mutex);
        }

        // Copy the input data to the local buffer
        char local_buf[BUF_SIZE];
        memcpy(local_buf, input_buf, BUF_SIZE);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Encrypt the local buffer
        for (int i = 0; i < BUF_SIZE; i++) {
            local_buf[i] ^= KEY[i % strlen(KEY)];
        }

        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Copy the encrypted data to the output buffer
        memcpy(output_buf, local_buf, BUF_SIZE);

        // Increment the output buffer index
        output_idx++;

        // Signal that the output buffer is not empty
        pthread_cond_signal(&cond_empty);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

// Define the decryption function
void *decrypt(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the output buffer to be not empty
        while (output_idx == 0) {
            pthread_cond_wait(&cond_empty, &mutex);
        }

        // Copy the output data to the local buffer
        char local_buf[BUF_SIZE];
        memcpy(local_buf, output_buf, BUF_SIZE);

        // Decrypt the local buffer
        for (int i = 0; i < BUF_SIZE; i++) {
            local_buf[i] ^= KEY[i % strlen(KEY)];
        }

        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Copy the decrypted data to the input buffer
        memcpy(input_buf, local_buf, BUF_SIZE);

        // Increment the input buffer index
        input_idx++;

        // Signal that the input buffer is not full
        pthread_cond_signal(&cond_full);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

// Define the main function
int main(int argc, char **argv) {
    // Create the encryption and decryption threads
    pthread_t encrypt_threads[NUM_THREADS];
    pthread_t decrypt_threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&encrypt_threads[i], NULL, encrypt, NULL);
        pthread_create(&decrypt_threads[i], NULL, decrypt, NULL);
    }

    // Read the input data from stdin
    while (fgets(input_buf, BUF_SIZE, stdin)) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Signal that the input buffer is full
        pthread_cond_signal(&cond_full);

        // Wait for the output buffer to be not empty
        pthread_cond_wait(&cond_empty, &mutex);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Write the output data to stdout
        printf("%s", output_buf);
    }

    // Join the encryption and decryption threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(encrypt_threads[i], NULL);
        pthread_join(decrypt_threads[i], NULL);
    }

    return 0;
}