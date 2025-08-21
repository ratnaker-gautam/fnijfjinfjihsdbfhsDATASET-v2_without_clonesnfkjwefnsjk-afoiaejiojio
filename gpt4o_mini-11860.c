//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 256
#define BLOCK_SIZE 16

void generate_key(unsigned char *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = (unsigned char)(i % 256);
    }
}

void xor_encrypt_decrypt(const unsigned char *input, unsigned char *output, const unsigned char *key, int length) {
    for (int i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % KEY_LENGTH];
    }
}

void print_hex(const unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

void pad_input(const unsigned char *input, unsigned char *padded, int original_length, int *new_length) {
    int padding_length = BLOCK_SIZE - (original_length % BLOCK_SIZE);
    *new_length = original_length + padding_length;
    memcpy(padded, input, original_length);
    for (int i = original_length; i < *new_length; i++) {
        padded[i] = (unsigned char)padding_length; // Use PKCS#7 padding
    }
}

void encrypt(const unsigned char *input, unsigned char *encrypted, unsigned char *key, int length) {
    unsigned char padded_input[length + BLOCK_SIZE];
    int new_length;
    pad_input(input, padded_input, length, &new_length);
    xor_encrypt_decrypt(padded_input, encrypted, key, new_length);
}

void decrypt(const unsigned char *encrypted, unsigned char *decrypted, unsigned char *key, int length) {
    unsigned char temp[length];
    xor_encrypt_decrypt(encrypted, temp, key, length);
    int padding_length = temp[length - 1]; // Last byte indicates padding length
    memcpy(decrypted, temp, length - padding_length); // Remove padding
}

int main() {
    unsigned char key[KEY_LENGTH];
    generate_key(key);

    const char *message = "Hello, World!";
    int message_length = strlen(message);
    
    unsigned char encrypted[BLOCK_SIZE * 2]; // Allocate for potential padding
    unsigned char decrypted[BLOCK_SIZE * 2];
    
    printf("Original message: %s\n", message);
    printf("Original message in hex: ");
    print_hex((unsigned char *)message, message_length);
    
    encrypt((unsigned char *)message, encrypted, key, message_length);
    
    printf("Encrypted message in hex: ");
    print_hex(encrypted, (message_length + BLOCK_SIZE) / BLOCK_SIZE * BLOCK_SIZE);

    decrypt(encrypted, decrypted, key, (message_length + BLOCK_SIZE) / BLOCK_SIZE * BLOCK_SIZE);
    
    printf("Decrypted message: ");
    // Null-terminate the decrypted string (assuming original was ASCII)
    decrypted[message_length] = '\0';
    printf("%s\n", decrypted);

    return 0;
}