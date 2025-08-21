//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16
#define IV_SIZE 16

// Define a custom cipher using a Caesar cipher with a twist
void caesar_cipher(char *plaintext, char *ciphertext, int shift)
{
    int i, j;
    for (i = 0; i < strlen(plaintext); i++) {
        char c = plaintext[i];
        if (c >= 'a' && c <= 'z') {
            // Shift letter by shift positions
            c = (c + shift) % 26;
        } else if (c >= 'A' && c <= 'Z') {
            // Shift letter by shift positions, but wrap around to lowercase
            c = (c + shift - 'A') % 26 + 'a';
        }
        ciphertext[j++] = c;
    }
}

int main() {
    // Generate a random key and IV
    unsigned char key[KEY_SIZE];
    unsigned char iv[IV_SIZE];
    generate_random_bytes(key, KEY_SIZE);
    generate_random_bytes(iv, IV_SIZE);

    // Encrypt the message
    char plaintext[] = "The quick brown fox jumps over the lazy dog";
    char ciphertext[strlen(plaintext) + 1];
    int shift = get_shift_from_key(key);
    caesar_cipher(plaintext, ciphertext, shift);

    // Print the encrypted message
    printf("Encrypted message: %s\n", ciphertext);

    // Decrypt the message
    char decrypted[strlen(ciphertext) + 1];
    shift = get_shift_from_key(key);
    caesar_cipher(ciphertext, decrypted, shift);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted);

    return 0;
}

// Utility functions
void generate_random_bytes(unsigned char *data, int size) {
    int i;
    for (i = 0; i < size; i++) {
        data[i] = (unsigned char)rand() % 256;
    }
}

int get_shift_from_key(unsigned char *key) {
    int i, j;
    int shift = 0;
    for (i = 0; i < KEY_SIZE; i++) {
        if (key[i] > 'Z' && key[i] < 'a') {
            // Shift by (key[i] - 'a') positions
            shift += (key[i] - 'a');
        } else if (key[i] > 'A' && key[i] < 'a') {
            // Shift by (key[i] - 'A') positions, but wrap around to lowercase
            shift += (key[i] - 'A') + 26;
        } else {
            // No shift for non-alphabetical characters
            shift = 0;
        }
    }
    return shift;
}