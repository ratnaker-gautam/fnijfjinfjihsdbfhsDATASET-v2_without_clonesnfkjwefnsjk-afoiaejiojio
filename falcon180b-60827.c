//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 1024

// Global buffer to hold plaintext message
char plaintext[BUFFER_SIZE] = "Hello, world!";

// Global buffer to hold ciphertext message
char ciphertext[BUFFER_SIZE];

// Global buffer to hold key
char key[BUFFER_SIZE] = "secret_key_123";

// Mutex for thread synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to encrypt plaintext using Caesar cipher
void *encrypt(void *arg) {
    int i, offset;
    char *message;

    // Get message from plaintext buffer
    pthread_mutex_lock(&mutex);
    message = plaintext;
    pthread_mutex_unlock(&mutex);

    // Encrypt message using Caesar cipher
    offset = atoi(key);
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                ciphertext[i] = (message[i] + offset - 65) % 26 + 65;
            } else {
                ciphertext[i] = (message[i] + offset - 97) % 26 + 97;
            }
        } else {
            ciphertext[i] = message[i];
        }
    }

    // Set ciphertext buffer
    pthread_mutex_lock(&mutex);
    strcpy(plaintext, ciphertext);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // Create threads for encryption
    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt, NULL);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print ciphertext
    printf("Ciphertext: %s\n", plaintext);

    return 0;
}