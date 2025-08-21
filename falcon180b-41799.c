//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16
#define ROUNDS 10

// Function to generate a random key
void generateKey(char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

// Function to encrypt the message
void encrypt(char *message, char *key, char *cipher) {
    int messageLength = strlen(message);
    int keyIndex = 0;

    for (int i = 0; i < messageLength; i++) {
        if (isalpha(message[i])) {
            cipher[i] = message[i] ^ key[keyIndex];
            keyIndex = (keyIndex + 1) % KEY_SIZE;
        } else {
            cipher[i] = message[i];
        }
    }
}

// Function to decrypt the message
void decrypt(char *cipher, char *key, char *message) {
    int cipherLength = strlen(cipher);
    int keyIndex = 0;

    for (int i = 0; i < cipherLength; i++) {
        if (isalpha(cipher[i])) {
            message[i] = cipher[i] ^ key[keyIndex];
            keyIndex = (keyIndex + 1) % KEY_SIZE;
        } else {
            message[i] = cipher[i];
        }
    }
}

// Function to perform the encryption and decryption
void process(char *message, char *key, char *cipher, int rounds) {
    for (int i = 0; i < rounds; i++) {
        encrypt(message, key, cipher);
        decrypt(cipher, key, message);
    }
}

int main() {
    srand(time(NULL));
    char message[256] = "Hello, World!";
    char key[KEY_SIZE] = {0};
    char cipher[256] = {0};

    generateKey(key);
    printf("Key: %s\n", key);
    printf("Message: %s\n", message);

    process(message, key, cipher, ROUNDS);

    printf("Encrypted message: %s\n", cipher);
    printf("Decrypted message: %s\n", cipher);

    return 0;
}