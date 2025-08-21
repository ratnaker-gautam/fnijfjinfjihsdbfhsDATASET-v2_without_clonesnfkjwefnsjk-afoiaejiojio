//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

// Function to generate a random key
void generate_key(unsigned char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt a block of data using the specified key
void encrypt_block(unsigned char *data, unsigned char *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        data[i] ^= key[i % KEY_LENGTH];
    }
}

// Function to decrypt a block of data using the specified key
void decrypt_block(unsigned char *data, unsigned char *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        data[i] ^= key[i % KEY_LENGTH];
    }
}

// Function to encrypt a file using the specified key
void encrypt_file(FILE *infile, FILE *outfile, unsigned char *key) {
    unsigned char buffer[BLOCK_SIZE];
    while (fread(buffer, BLOCK_SIZE, 1, infile) == 1) {
        encrypt_block(buffer, key);
        fwrite(buffer, BLOCK_SIZE, 1, outfile);
    }
}

// Function to decrypt a file using the specified key
void decrypt_file(FILE *infile, FILE *outfile, unsigned char *key) {
    unsigned char buffer[BLOCK_SIZE];
    while (fread(buffer, BLOCK_SIZE, 1, infile) == 1) {
        decrypt_block(buffer, key);
        fwrite(buffer, BLOCK_SIZE, 1, outfile);
    }
}

int main() {
    unsigned char key[KEY_LENGTH];
    generate_key(key);

    FILE *infile = fopen("input.txt", "rb");
    if (infile == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    FILE *outfile = fopen("output.enc", "wb");
    if (outfile == NULL) {
        printf("Error opening output file\n");
        fclose(infile);
        return 1;
    }

    encrypt_file(infile, outfile, key);

    fclose(infile);
    fclose(outfile);

    infile = fopen("output.enc", "rb");
    outfile = fopen("output.dec", "wb");

    decrypt_file(infile, outfile, key);

    fclose(infile);
    fclose(outfile);

    return 0;
}