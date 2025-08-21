//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <time.h>

#define PASSPHRASE "peaceful_ encryption_key"
#define BLOCK_SIZE 16

void encrypt(char *message, int length);
void decrypt(char *message, int length);

int main() {
    char message[] = "Hello, world!";
    int length = strlen(message);

    // Encrypt the message
    encrypt(message, length);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(message, length);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}

void encrypt(char *message, int length) {
    // Generate a random key
    char key[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        key[i] = 'a' + (rand() % 26);
    }

    // Encrypt the message
    for (int i = 0; i < length; i++) {
        char current = message[i];
        char next = (current + PASSPHRASE[i % strlen(PASSPHRASE)] % 26) % 26;
        message[i] = next;
    }
}

void decrypt(char *message, int length) {
    // Generate a random key
    char key[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        key[i] = 'a' + (rand() % 26);
    }

    // Decrypt the message
    for (int i = 0; i < length; i++) {
        char current = message[i];
        char next = (current - PASSPHRASE[i % strlen(PASSPHRASE)] % 26) % 26;
        message[i] = next;
    }
}