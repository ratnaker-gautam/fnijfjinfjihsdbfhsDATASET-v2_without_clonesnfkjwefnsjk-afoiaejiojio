//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define MESSAGE_LENGTH 32

// Generate a random key
void generate_key(char* key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

// Encrypt the message using the key
void encrypt(char* message, char* key) {
    int i, j, k;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        for (j = 0; j < KEY_LENGTH; j++) {
            k = (message[i] + key[j]) % 26;
            message[i] = k + 'a';
        }
    }
}

// Decrypt the message using the key
void decrypt(char* message, char* key) {
    int i, j, k;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        for (j = 0; j < KEY_LENGTH; j++) {
            k = (message[i] - key[j]) % 26;
            message[i] = k + 'a';
        }
    }
}

int main() {
    char message[] = "The quick brown fox jumps over the lazy dog";
    char key[] = "The quick brown fox jumps over the lazy dog";

    generate_key(key);

    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}