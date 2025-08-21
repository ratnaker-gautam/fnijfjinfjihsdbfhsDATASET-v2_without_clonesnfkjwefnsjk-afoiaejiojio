//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 0xAA  // Simple XOR key for encryption/decryption
#define BUFFER_SIZE 1024

// Function to encrypt or decrypt a file
void encryptDecryptFile(const char *inputFileName, const char *outputFileName) {
    FILE *inputFile = fopen(inputFileName, "rb");
    if (inputFile == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", inputFileName);
        exit(EXIT_FAILURE);
    }

    FILE *outputFile = fopen(outputFileName, "wb");
    if (outputFile == NULL) {
        fclose(inputFile);
        fprintf(stderr, "Error opening output file: %s\n", outputFileName);
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t bytesRead;

    // Read the file in chunks and perform the XOR operation
    while ((bytesRead = fread(buffer, sizeof(unsigned char), BUFFER_SIZE, inputFile)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            buffer[i] ^= KEY;  // XOR encryption/decryption
        }
        fwrite(buffer, sizeof(unsigned char), bytesRead, outputFile);
    }

    fclose(inputFile);
    fclose(outputFile);
}

// Function to display a simple usage message
void displayUsage() {
    printf("Simple C File Encryptor\n");
    printf("Usage: ./file_encryptor <input_file> <output_file>\n");
}

int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 3) {
        displayUsage();
        return EXIT_FAILURE;
    }

    // Get the input and output file names from command line arguments
    const char *inputFileName = argv[1];
    const char *outputFileName = argv[2];

    // Encrypting the file
    printf("Encrypting file: %s\n", inputFileName);
    encryptDecryptFile(inputFileName, outputFileName);
    printf("Encrypted output written to: %s\n", outputFileName);

    // Optionally, decrypt the file to verify functionality
    printf("Decrypting back to verify: %s\n", outputFileName);
    char decryptedFileName[256];
    snprintf(decryptedFileName, sizeof(decryptedFileName), "decrypted_%s", outputFileName);
    encryptDecryptFile(outputFileName, decryptedFileName);
    printf("Decrypted output written to: %s\n", decryptedFileName);

    return EXIT_SUCCESS;
}