//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64

// Function to generate a random key
void generate_key(unsigned char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt the message using the key
void encrypt(unsigned char *message, int message_len, unsigned char *key, unsigned char *ciphertext) {
    int i, j;
    int remainder;

    for (i = 0; i < message_len; i += BLOCK_SIZE) {
        for (j = i; j < i + BLOCK_SIZE && j < message_len; j++) {
            ciphertext[j] = message[j] ^ key[j % KEY_SIZE];
        }
    }
}

// Function to decrypt the ciphertext using the key
void decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key, unsigned char *message) {
    int i, j;
    int remainder;

    for (i = 0; i < ciphertext_len; i += BLOCK_SIZE) {
        for (j = i; j < i + BLOCK_SIZE && j < ciphertext_len; j++) {
            message[j] = ciphertext[j] ^ key[j % KEY_SIZE];
        }
    }
}

// Function to test the encryption and decryption
int main() {
    unsigned char key[KEY_SIZE];
    unsigned char message[100];
    unsigned char ciphertext[100];
    int message_len;
    int ciphertext_len;

    // Generate a random key
    generate_key(key);

    // Get the message from the user
    printf("Enter a message to encrypt: ");
    scanf("%s", message);
    message_len = strlen(message);

    // Encrypt the message using the key
    encrypt(message, message_len, key, ciphertext);

    // Print the ciphertext
    printf("Ciphertext: ");
    for (int i = 0; i < ciphertext_len; i++) {
        printf("%02X", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext using the key
    decrypt(ciphertext, ciphertext_len, key, message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}