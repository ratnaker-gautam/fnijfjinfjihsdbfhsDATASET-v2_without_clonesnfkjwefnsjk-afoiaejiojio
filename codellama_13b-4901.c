//Code Llama-13B DATASET v1.0 Category: File Encyptor ; Style: medieval
// Medieval File Encryptor
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// define encryption key
#define KEY 0xDEADBEEF

// function to encrypt a file
void encrypt_file(char *input_file, char *output_file) {
    // open input and output files
    FILE *in = fopen(input_file, "rb");
    FILE *out = fopen(output_file, "wb");

    // read input file byte by byte
    char buffer[1024];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), in)) > 0) {
        // encrypt each byte using XOR with key
        for (size_t i = 0; i < bytes_read; i++) {
            buffer[i] ^= KEY;
        }

        // write encrypted bytes to output file
        fwrite(buffer, 1, bytes_read, out);
    }

    // close input and output files
    fclose(in);
    fclose(out);
}

// function to decrypt a file
void decrypt_file(char *input_file, char *output_file) {
    // open input and output files
    FILE *in = fopen(input_file, "rb");
    FILE *out = fopen(output_file, "wb");

    // read input file byte by byte
    char buffer[1024];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), in)) > 0) {
        // decrypt each byte using XOR with key
        for (size_t i = 0; i < bytes_read; i++) {
            buffer[i] ^= KEY;
        }

        // write decrypted bytes to output file
        fwrite(buffer, 1, bytes_read, out);
    }

    // close input and output files
    fclose(in);
    fclose(out);
}

int main() {
    // encrypt file
    encrypt_file("input.txt", "output.txt");

    // decrypt file
    decrypt_file("output.txt", "decrypted.txt");

    return 0;
}