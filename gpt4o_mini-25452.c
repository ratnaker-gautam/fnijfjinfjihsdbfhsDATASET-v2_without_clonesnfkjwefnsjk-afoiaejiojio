//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_TEXT_SIZE 1024
#define NUM_THREADS 4
#define SHIFT 3 // Number of positions to shift for the cipher

char message[MAX_TEXT_SIZE];
char encrypted[MAX_TEXT_SIZE];
char decrypted[MAX_TEXT_SIZE];

typedef struct {
    int thread_id;
    int start_idx;
    int end_idx;
} ThreadData;

void* encrypt_segment(void* args) {
    ThreadData* data = (ThreadData*)args;
    for (int i = data->start_idx; i < data->end_idx; ++i) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            encrypted[i] = (message[i] - 'a' + SHIFT) % 26 + 'a';
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            encrypted[i] = (message[i] - 'A' + SHIFT) % 26 + 'A';
        } else {
            encrypted[i] = message[i]; // Non-alphabetic characters remain unchanged
        }
    }
    pthread_exit(0);
}

void* decrypt_segment(void* args) {
    ThreadData* data = (ThreadData*)args;
    for (int i = data->start_idx; i < data->end_idx; ++i) {
        if (encrypted[i] >= 'a' && encrypted[i] <= 'z') {
            decrypted[i] = (encrypted[i] - 'a' - SHIFT + 26) % 26 + 'a';
        } else if (encrypted[i] >= 'A' && encrypted[i] <= 'Z') {
            decrypted[i] = (encrypted[i] - 'A' - SHIFT + 26) % 26 + 'A';
        } else {
            decrypted[i] = encrypted[i]; // Non-alphabetic characters remain unchanged
        }
    }
    pthread_exit(0);
}

int main() {
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_TEXT_SIZE, stdin);
    message[strcspn(message, "\n")] = 0; // Remove trailing newline character

    int message_length = strlen(message);
    pthread_t encrypt_threads[NUM_THREADS];
    pthread_t decrypt_threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Create threads to encrypt the message
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_data[i].thread_id = i;
        thread_data[i].start_idx = (message_length / NUM_THREADS) * i;
        thread_data[i].end_idx = (i == NUM_THREADS - 1) ? message_length : (message_length / NUM_THREADS) * (i + 1);
        pthread_create(&encrypt_threads[i], NULL, encrypt_segment, (void*)&thread_data[i]);
    }

    // Wait for all encryption threads to complete
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(encrypt_threads[i], NULL);
    }

    printf("Encrypted message: %s\n", encrypted);

    // Create threads to decrypt the message
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_data[i].thread_id = i;
        thread_data[i].start_idx = (message_length / NUM_THREADS) * i;
        thread_data[i].end_idx = (i == NUM_THREADS - 1) ? message_length : (message_length / NUM_THREADS) * (i + 1);
        pthread_create(&decrypt_threads[i], NULL, decrypt_segment, (void*)&thread_data[i]);
    }

    // Wait for all decryption threads to complete
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(decrypt_threads[i], NULL);
    }

    // Null-terminate the decrypted message
    decrypted[message_length] = '\0';
    printf("Decrypted message: %s\n", decrypted);

    return 0;
}