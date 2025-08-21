//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define ENCRYPTION_KEY 0x123456789ABCDEF0

// Function to encrypt a single byte using a 64-bit key
uint8_t encrypt_byte(uint8_t plaintext, uint64_t key) {
    return plaintext ^ (uint8_t)(key >> (8 * ((key >> 56) & 7)));
}

// Function to encrypt a buffer of data using a 64-bit key
void encrypt_buffer(void *data, size_t size, uint64_t key) {
    uint8_t *buffer = (uint8_t *)data;
    for (size_t i = 0; i < size; i++) {
        buffer[i] = encrypt_byte(buffer[i], key);
    }
}

// Function to decrypt a buffer of data using a 64-bit key
void decrypt_buffer(void *data, size_t size, uint64_t key) {
    uint8_t *buffer = (uint8_t *)data;
    for (size_t i = 0; i < size; i++) {
        buffer[i] = encrypt_byte(buffer[i], key);
    }
}

// Function to generate a random 64-bit key
uint64_t generate_random_key() {
    uint64_t key;
    FILE *fp;
    fp = fopen("/dev/urandom", "rb");
    if (fp == NULL) {
        perror("Error opening /dev/urandom");
        exit(1);
    }
    fread(&key, sizeof(key), 1, fp);
    fclose(fp);
    return key;
}

int main() {
    // Generate a random 64-bit key
    uint64_t key = generate_random_key();

    // Print the key
    printf("Encryption key: 0x%016llx\n", key);

    // Encrypt a buffer of data
    char buffer[] = "Hello, world!";
    size_t size = strlen(buffer);
    encrypt_buffer(buffer, size, key);

    // Print the encrypted buffer
    printf("Encrypted buffer:\n");
    for (size_t i = 0; i < size; i++) {
        printf("%02x ", buffer[i]);
    }
    printf("\n");

    // Decrypt the buffer
    decrypt_buffer(buffer, size, key);

    // Print the decrypted buffer
    printf("Decrypted buffer:\n");
    printf("%s\n", buffer);

    return 0;
}