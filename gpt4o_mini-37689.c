//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 256 // Key length in bits
#define BLOCK_SIZE 16  // AES block size (128 bits / 8)

// Function to generate a random key
void generate_key(unsigned char *key) {
    for(int i = 0; i < KEY_LENGTH / 8; i++) {
        key[i] = rand() % 256; // Random byte from 0 to 255
    }
}

// Simple XOR encryption/decryption
void xor_encrypt_decrypt(const unsigned char *input, unsigned char *output, const unsigned char *key, size_t length) {
    for (size_t i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % (KEY_LENGTH / 8)];
    }
}

// Utility function to print in hexadecimal
void print_hex(const unsigned char *data, size_t length) {
    for(size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

// Main encryption/decryption process
void process_files(const char *input_file, const char *output_file, unsigned char *key, int encrypt) {
    FILE *in_fp = fopen(input_file, "rb");
    FILE *out_fp = fopen(output_file, "wb");

    if (!in_fp || !out_fp) {
        fprintf(stderr, "Error opening files.\n");
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[BLOCK_SIZE];
    unsigned char output[BLOCK_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, in_fp)) > 0) {
        if (encrypt) {
            xor_encrypt_decrypt(buffer, output, key, bytes_read);
            fwrite(output, 1, bytes_read, out_fp);
        } else {
            xor_encrypt_decrypt(buffer, output, key, bytes_read);
            fwrite(output, 1, bytes_read, out_fp);
        }
    }

    fclose(in_fp);
    fclose(out_fp);
}

int main() {
    srand(time(NULL));

    unsigned char key[KEY_LENGTH / 8];
    generate_key(key);

    printf("Generated Key: ");
    print_hex(key, KEY_LENGTH / 8);

    const char *input_file = "input.txt";
    const char *encrypted_file = "encrypted.bin";
    const char *decrypted_file = "decrypted.txt";

    printf("Encrypting %s...\n", input_file);
    process_files(input_file, encrypted_file, key, 1);
    printf("Encryption completed. Output saved in %s.\n", encrypted_file);

    printf("Decrypting %s...\n", encrypted_file);
    process_files(encrypted_file, decrypted_file, key, 0);
    printf("Decryption completed. Output saved in %s.\n", decrypted_file);

    return 0;
}