//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Function to encrypt a file using XOR encryption
void encryptFile(char *inputFile, char *outputFile, char *key) {
    // Open the input and output files
    FILE *in = fopen(inputFile, "rb");
    FILE *out = fopen(outputFile, "wb");

    // Read the key into a buffer
    unsigned char k[16];
    fread(k, 1, 16, in);

    // Encrypt the file
    unsigned char c;
    while (fread(&c, 1, 1, in) == 1) {
        c ^= key[0];
        fwrite(&c, 1, 1, out);
    }

    // Close the files
    fclose(in);
    fclose(out);
}

// Function to decrypt a file using XOR encryption
void decryptFile(char *inputFile, char *outputFile, char *key) {
    // Open the input and output files
    FILE *in = fopen(inputFile, "rb");
    FILE *out = fopen(outputFile, "wb");

    // Read the key into a buffer
    unsigned char k[16];
    fread(k, 1, 16, in);

    // Decrypt the file
    unsigned char c;
    while (fread(&c, 1, 1, in) == 1) {
        c ^= key[0];
        fwrite(&c, 1, 1, out);
    }

    // Close the files
    fclose(in);
    fclose(out);
}

// Function to generate a random key
void generateKey(char *key) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random key
    for (int i = 0; i < 16; i++) {
        key[i] = rand() % 256;
    }
}

// Main function
int main() {
    // Declare the input and output file names
    char inputFile[] = "input.txt";
    char outputFile[] = "output.txt";

    // Declare the key
    char key[16];

    // Generate a random key
    generateKey(key);

    // Encrypt the file
    encryptFile(inputFile, outputFile, key);

    // Decrypt the file
    decryptFile(outputFile, "decrypted.txt", key);

    return 0;
}