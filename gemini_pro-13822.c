//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 4  // Number of threads to use
#define BUFFER_SIZE 1024  // Size of the buffer to use

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to signal when the buffer is full
pthread_cond_t cond_full;

// Condition variable to signal when the buffer is empty
pthread_cond_t cond_empty;

// Buffer to hold the encrypted data
char buffer[BUFFER_SIZE];

// Index of the next character to be encrypted
int in = 0;

// Index of the next character to be decrypted
int out = 0;

// Flag to indicate whether the buffer is full
int is_full = 0;

// Flag to indicate whether the buffer is empty
int is_empty = 1;

// Encryption key
unsigned char key[] = "0123456789ABCDEF";

// Encryption function
void encrypt(char *data) {
    for (int i = 0; i < strlen(data); i++) {
        data[i] ^= key[i % strlen(key)];
    }
}

// Decryption function
void decrypt(char *data) {
    for (int i = 0; i < strlen(data); i++) {
        data[i] ^= key[i % strlen(key)];
    }
}

// Thread function to encrypt data
void *encrypt_thread(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the buffer to be empty
        while (is_full) {
            pthread_cond_wait(&cond_empty, &mutex);
        }

        // Encrypt the data
        encrypt(buffer);

        // Update the buffer index
        in = (in + 1) % BUFFER_SIZE;

        // Signal that the buffer is full
        is_full = 1;
        is_empty = 0;
        pthread_cond_signal(&cond_full);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

// Thread function to decrypt data
void *decrypt_thread(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the buffer to be full
        while (is_empty) {
            pthread_cond_wait(&cond_full, &mutex);
        }

        // Decrypt the data
        decrypt(buffer);

        // Update the buffer index
        out = (out + 1) % BUFFER_SIZE;

        // Signal that the buffer is empty
        is_full = 0;
        is_empty = 1;
        pthread_cond_signal(&cond_empty);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    // Initialize the mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond_full, NULL);
    pthread_cond_init(&cond_empty, NULL);

    // Create the threads
    pthread_t encrypt_threads[NUM_THREADS];
    pthread_t decrypt_threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&encrypt_threads[i], NULL, encrypt_thread, NULL);
        pthread_create(&decrypt_threads[i], NULL, decrypt_thread, NULL);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(encrypt_threads[i], NULL);
        pthread_join(decrypt_threads[i], NULL);
    }

    // Destroy the mutex and condition variables
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond_full);
    pthread_cond_destroy(&cond_empty);

    return 0;
}