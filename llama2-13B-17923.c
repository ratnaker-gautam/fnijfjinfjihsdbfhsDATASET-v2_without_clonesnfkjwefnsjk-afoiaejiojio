//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 10
#define MESSAGE_LENGTH 25

// Function to generate a random key
void generate_key(char *key) {
    int i, j;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = (rand() % 26) + 'A';
    }
}

// Function to encrypt a message
void encrypt_message(char *message, char *key) {
    int i, j, k;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        // Shift the message by the corresponding key value
        for (j = 0; j < KEY_LENGTH; j++) {
            k = (message[i] - key[j]) % 26;
            message[i] = (k + 26) % 26 + 'A';
        }
    }
}

// Function to decrypt an encrypted message
void decrypt_message(char *message, char *key) {
    int i, j, k;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        // Shift the message by the corresponding key value in reverse
        for (j = 0; j < KEY_LENGTH; j++) {
            k = (message[i] - key[KEY_LENGTH - j - 1]) % 26;
            message[i] = (k + 26) % 26 + 'A';
        }
    }
}

int main() {
    char message[] = "This is a secret message!";
    char key[] = "0123456789abcdef";

    generate_key(key);

    encrypt_message(message, key);
    printf("Encrypted message: %s\n", message);

    decrypt_message(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}