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
        key[i] = (rand() % 2) ? 'A' : 'a';
    }
}

// Encrypt the message
void encrypt(char* message, char* key) {
    int i, j;
    char c;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        c = message[i];
        for (j = 0; j < KEY_LENGTH; j++) {
            if (c == key[j]) {
                message[i] = (char)((c - key[j]) % 2 ? 'A' : 'a');
                break;
            }
        }
    }
}

// Decrypt the message
void decrypt(char* message, char* key) {
    int i, j;
    char c;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        c = message[i];
        for (j = 0; j < KEY_LENGTH; j++) {
            if (c == (char)('A' + key[j])) {
                message[i] = (char)((c - (char)('A' + key[j])) % 2 ? 'a' : 'A');
                break;
            }
        }
    }
}

int main() {
    char message[] = "The quick brown fox jumps over the lazy dog.";
    char key[] = "The quick brown fox jumps over the lazy dog.";
    generate_key(key);
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);
    return 0;
}