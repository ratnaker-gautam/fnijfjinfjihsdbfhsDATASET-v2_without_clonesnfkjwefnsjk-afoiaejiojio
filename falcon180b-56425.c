//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 100

// The encryption key
char key[] = "mysecretkey123";

// The message to be encrypted
char message[] = "Hello, World!";

// The encrypted message buffer
char encrypted_message[BUFFER_SIZE];

// Function to encrypt the message
void *encrypt(void *arg) {
    int i, j;
    char message_copy[BUFFER_SIZE];

    // Copy the message to the local buffer
    strcpy(message_copy, message);

    // Encrypt the message
    for (i = 0, j = 0; message_copy[i]!= '\0'; i++) {
        message_copy[i] = message_copy[i] ^ key[j];
        j = (j + 1) % strlen(key);
    }

    // Copy the encrypted message back to the global buffer
    strcpy(encrypted_message, message_copy);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt, NULL);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    return 0;
}