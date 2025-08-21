//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

// Function to generate a random key
void generate_key(unsigned char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt a block of data using the key
void encrypt_block(unsigned char* data, unsigned char* key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        data[i] ^= key[i % KEY_SIZE];
    }
}

// Function to decrypt a block of data using the key
void decrypt_block(unsigned char* data, unsigned char* key) {
    encrypt_block(data, key);
}

// Function to encrypt a file
void encrypt_file(FILE* input_file, FILE* output_file, unsigned char* key) {
    unsigned char buffer[BLOCK_SIZE];
    while (fread(buffer, 1, BLOCK_SIZE, input_file) == BLOCK_SIZE) {
        encrypt_block(buffer, key);
        fwrite(buffer, 1, BLOCK_SIZE, output_file);
    }
}

// Function to decrypt a file
void decrypt_file(FILE* input_file, FILE* output_file, unsigned char* key) {
    unsigned char buffer[BLOCK_SIZE];
    while (fread(buffer, 1, BLOCK_SIZE, input_file) == BLOCK_SIZE) {
        decrypt_block(buffer, key);
        fwrite(buffer, 1, BLOCK_SIZE, output_file);
    }
}

int main() {
    srand(time(NULL));

    // Generate a random key
    unsigned char key[KEY_SIZE];
    generate_key(key);

    // Encrypt a file
    FILE* input_file = fopen("input.txt", "rb");
    FILE* output_file = fopen("encrypted.txt", "wb");
    encrypt_file(input_file, output_file, key);
    fclose(input_file);
    fclose(output_file);

    // Decrypt the encrypted file
    input_file = fopen("encrypted.txt", "rb");
    output_file = fopen("decrypted.txt", "wb");
    decrypt_file(input_file, output_file, key);
    fclose(input_file);
    fclose(output_file);

    return 0;
}