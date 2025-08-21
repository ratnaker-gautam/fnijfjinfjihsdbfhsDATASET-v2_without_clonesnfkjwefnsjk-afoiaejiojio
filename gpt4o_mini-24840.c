//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_INPUT_LENGTH 1024
#define SHIFT 3

// Structure to hold input and output data
typedef struct {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH];
} EncryptData;

// Function to perform Caesar cipher encryption
void* encrypt(void* arg) {
    EncryptData* data = (EncryptData*)arg;
    int len = strlen(data->input);
    for (int i = 0; i < len; i++) {
        char ch = data->input[i];
        if (ch >= 'a' && ch <= 'z') {
            data->output[i] = (ch - 'a' + SHIFT) % 26 + 'a';
        } else if (ch >= 'A' && ch <= 'Z') {
            data->output[i] = (ch - 'A' + SHIFT) % 26 + 'A';
        } else {
            data->output[i] = ch; // Non-alphabetical characters are unchanged
        }
    }
    data->output[len] = '\0'; // Null-terminate encrypted string
    return NULL;
}

int main() {
    pthread_t encrypt_thread;
    EncryptData data;

    // Get user input
    printf("Enter a string to encrypt: ");
    fgets(data.input, MAX_INPUT_LENGTH, stdin);
    
    // Remove newline character from the input if present
    size_t len = strlen(data.input);
    if (len > 0 && data.input[len - 1] == '\n') {
        data.input[len - 1] = '\0';
    }

    // Create a new thread for encryption
    if (pthread_create(&encrypt_thread, NULL, encrypt, (void*)&data) != 0) {
        perror("Failed to create thread");
        return EXIT_FAILURE;
    }

    // Wait for the encryption thread to finish
    pthread_join(encrypt_thread, NULL);

    // Display the encrypted string
    printf("Encrypted string: %s\n", data.output);

    return EXIT_SUCCESS;
}