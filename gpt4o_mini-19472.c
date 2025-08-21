//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16  // AES-128
#define BLOCK_SIZE 16
#define MAX_BUFFER 1024

// Function to generate a random key
void generate_key(unsigned char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

// Simple XOR Encryption/Decryption function
void xor_encrypt_decrypt(const unsigned char *input, unsigned char *output, const unsigned char *key, size_t length) {
    for (size_t i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
}

// Function to read data from file
size_t read_file(const char *filename, unsigned char *buffer) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file for reading");
        return 0;
    }
    size_t bytesRead = fread(buffer, 1, MAX_BUFFER, file);
    fclose(file);
    return bytesRead;
}

// Function to write data to file
void write_file(const char *filename, const unsigned char *buffer, size_t length) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Error opening file for writing");
        return;
    }
    fwrite(buffer, 1, length, file);
    fclose(file);
}

// Function to print the binary data in hex format
void print_hex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

// Main Driver Function
int main() {
    srand(time(NULL));  // Seed the random number generator

    unsigned char key[KEY_SIZE];
    unsigned char buffer[MAX_BUFFER];
    unsigned char encrypted[MAX_BUFFER];
    unsigned char decrypted[MAX_BUFFER];

    // Generate a random key
    generate_key(key);
    printf("Generated Key:\n");
    print_hex(key, KEY_SIZE);

    // Read the input from a file
    size_t length = read_file("input.txt", buffer);
    if (length == 0) {
        fprintf(stderr, "Failed to read input file or file is empty.\n");
        return 1;
    }
    printf("Original Data:\n");
    print_hex(buffer, length);

    // Encrypt the data
    xor_encrypt_decrypt(buffer, encrypted, key, length);
    printf("Encrypted Data:\n");
    print_hex(encrypted, length);

    // Write the encrypted data to a file
    write_file("encrypted.bin", encrypted, length);

    // Decrypt the data
    xor_encrypt_decrypt(encrypted, decrypted, key, length);
    printf("Decrypted Data:\n");
    print_hex(decrypted, length);

    // Write the decrypted data back to a file
    write_file("decrypted.txt", decrypted, length);

    printf("Encryption and Decryption completed successfully.\n");
    return 0;
}