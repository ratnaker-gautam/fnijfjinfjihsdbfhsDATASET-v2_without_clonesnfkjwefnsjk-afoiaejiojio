//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 20
#define MAX_MESSAGE_SIZE 50

// Structure to hold the encryption parameters
struct encryption_params {
    char key[MAX_KEY_SIZE];
    int key_length;
};

// Function to generate a random key
void generate_key(struct encryption_params *params) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        params->key[i] = rand() % 26 + 'A';
    }
    params->key_length = strlen(params->key);
}

// Function to encrypt a message using the Caesar Cipher
void encrypt_message(char *message, struct encryption_params *params) {
    int i, j;
    for (i = 0; i < strlen(message); i++) {
        // Shift the letter by the given number of positions
        j = (message[i] - 'A') + params->key_length * (params->key[i % params->key_length] - 'A');
        if (j > 'Z') {
            j = j - 26;
        }
        message[i] = j + 'A';
    }
}

// Function to decrypt a message using the Caesar Cipher
void decrypt_message(char *message, struct encryption_params *params) {
    int i, j;
    for (i = 0; i < strlen(message); i++) {
        // Shift the letter by the given number of positions in reverse
        j = (message[i] - 'A') - params->key_length * (params->key[i % params->key_length] - 'A');
        if (j < 'A') {
            j = j + 26;
        }
        message[i] = j + 'A';
    }
}

int main() {
    struct encryption_params params;
    generate_key(&params);
    char message[] = "Hello, world!";
    encrypt_message(message, &params);
    decrypt_message(message, &params);
    printf("%s\n", message);
    return 0;
}