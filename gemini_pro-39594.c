//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the key to use for encryption
#define KEY "This is a secret key"

// Define the number of threads to use
#define NUM_THREADS 4

// Structure to hold the data for each thread
typedef struct {
    char *plaintext;
    char *ciphertext;
    int length;
} thread_data_t;

// Function to encrypt a block of data
void *encrypt_block(void *args) {
    thread_data_t *data = (thread_data_t *)args;

    // Encrypt the plaintext using the key
    for (int i = 0; i < data->length; i++) {
        data->ciphertext[i] = data->plaintext[i] ^ KEY[i % strlen(KEY)];
    }

    return NULL;
}

int main() {
    // Get the plaintext from the user
    char plaintext[1024];
    printf("Enter the plaintext to encrypt: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    // Remove the newline character from the plaintext
    plaintext[strcspn(plaintext, "\n")] = 0;

    // Get the length of the plaintext
    int length = strlen(plaintext);

    // Allocate memory for the ciphertext
    char *ciphertext = malloc(length + 1);

    // Create the thread data structures
    thread_data_t data[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].plaintext = plaintext + (i * length / NUM_THREADS);
        data[i].ciphertext = ciphertext + (i * length / NUM_THREADS);
        data[i].length = length / NUM_THREADS;
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt_block, &data[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the encrypted message
    printf("Encrypted message: %s\n", ciphertext);

    // Free the memory allocated for the ciphertext
    free(ciphertext);

    return 0;
}