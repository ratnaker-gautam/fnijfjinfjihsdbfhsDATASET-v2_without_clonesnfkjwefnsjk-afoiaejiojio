//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_SIZE 1024
#define KEY_SIZE 16  // AES-128 uses a 16-byte key

void generate_random_key(unsigned char *key, int size) {
    for(int i = 0; i < size; i++) {
        key[i] = rand() % 256; // Generate random byte
    }
}

void print_hex(const unsigned char *data, size_t length) {
    for(size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

void xor_encrypt_decrypt(const unsigned char *input, unsigned char *output, const unsigned char *key, size_t length) {
    for(size_t i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
}

void encrypt(const unsigned char *plaintext, unsigned char *ciphertext, const unsigned char *key) {
    xor_encrypt_decrypt(plaintext, ciphertext, key, strlen((const char *)plaintext));
}

void decrypt(const unsigned char *ciphertext, unsigned char *plaintext, const unsigned char *key, size_t length) {
    xor_encrypt_decrypt(ciphertext, plaintext, key, length);
    plaintext[length] = '\0'; // Null terminate the plaintext
}

int main() {
    srand(time(NULL)); // Seed random number generator

    unsigned char key[KEY_SIZE];
    generate_random_key(key, KEY_SIZE);
    printf("Generated Key: ");
    print_hex(key, KEY_SIZE);

    char input[MAX_INPUT_SIZE];
    printf("Enter the plaintext to encrypt: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    unsigned char ciphertext[MAX_INPUT_SIZE];
    encrypt((unsigned char *)input, ciphertext, key);
    
    printf("Ciphertext: ");
    print_hex(ciphertext, strlen(input));

    unsigned char decryptedtext[MAX_INPUT_SIZE];
    decrypt(ciphertext, decryptedtext, key, strlen(input));

    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}