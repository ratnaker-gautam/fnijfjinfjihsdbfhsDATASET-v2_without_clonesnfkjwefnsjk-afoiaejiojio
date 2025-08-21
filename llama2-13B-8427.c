//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 256
#define BLOCK_SIZE 16

void encrypt(char *plaintext, char *ciphertext, int key[]);
void decrypt(char *ciphertext, char *plaintext, int key[]);

int main() {
    char plaintext[] = "Hello, World!";
    char ciphertext[BLOCK_SIZE];
    int key[KEY_SIZE];

    // Generate a random key
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }

    // Encrypt the plaintext
    encrypt(plaintext, ciphertext, key);

    // Print the ciphertext
    printf("Encrypted message: %s\n", ciphertext);

    // Decrypt the ciphertext
    decrypt(ciphertext, plaintext, key);

    // Print the decrypted plaintext
    printf("Decrypted message: %s\n", plaintext);

    return 0;
}

void encrypt(char *plaintext, char *ciphertext, int key[]) {
    for (int i = 0; i < strlen(plaintext); i++) {
        // Calculate the XOR of the plaintext character and the corresponding key element
        int xor = plaintext[i] ^ key[i % KEY_SIZE];

        // Encode the XOR value as a binary string
        char binary[BLOCK_SIZE];
        for (int j = 0; j < BLOCK_SIZE; j++) {
            binary[j] = xor & 0x1;
            xor >>= 1;
        }

        // Copy the binary string to the ciphertext
        memcpy(ciphertext + i * BLOCK_SIZE, binary, BLOCK_SIZE);
    }
}

void decrypt(char *ciphertext, char *plaintext, int key[]) {
    for (int i = 0; i < strlen(ciphertext); i++) {
        // Decode the binary string at the current position in the ciphertext
        char binary[BLOCK_SIZE];
        for (int j = 0; j < BLOCK_SIZE; j++) {
            binary[j] = ciphertext[i * BLOCK_SIZE + j] - '0';
        }

        // Calculate the XOR of the binary string and the corresponding key element
        int xor = binary[0] ^ key[0];
        for (int j = 1; j < BLOCK_SIZE; j++) {
            xor ^= binary[j] ^ key[j % KEY_SIZE];
        }

        // Convert the XOR value back to a plaintext character
        plaintext[i] = xor & 0xFF;
    }
}