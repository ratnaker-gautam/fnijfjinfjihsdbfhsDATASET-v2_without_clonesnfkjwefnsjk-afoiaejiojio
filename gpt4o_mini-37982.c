//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 0xAA // Simple XOR encryption key, feel free to change it

void encryptDecrypt(FILE *inputFile, FILE *outputFile) {
    char ch;

    // Loop through the file until the end
    while ((ch = fgetc(inputFile)) != EOF) {
        // Apply XOR with the KEY for encryption/decryption
        fputc(ch ^ KEY, outputFile);
    }
}

void handleFile(const char *inputFileName, const char *outputFileName) {
    FILE *inputFile = fopen(inputFileName, "rb");
    if (inputFile == NULL) {
        printf("Error opening input file: %s\n", inputFileName);
        exit(EXIT_FAILURE);
    }

    FILE *outputFile = fopen(outputFileName, "wb");
    if (outputFile == NULL) {
        printf("Error creating output file: %s\n", outputFileName);
        fclose(inputFile);
        exit(EXIT_FAILURE);
    }

    // Encrypt or Decrypt the file
    encryptDecrypt(inputFile, outputFile);

    printf("File %s processed successfully as %s!\n", inputFileName, outputFileName);

    // Close files
    fclose(inputFile);
    fclose(outputFile);
}

void printUsage() {
    printf("Usage: file_encryptor <input_file> <output_file>\n");
    printf("Example: ./file_encryptor secret.txt secret.enc\n");
}

int main(int argc, char *argv[]) {
    // Check for valid number of arguments
    if (argc != 3) {
        printUsage();
        return EXIT_FAILURE;
    }

    const char *inputFileName = argv[1];
    const char *outputFileName = argv[2];

    handleFile(inputFileName, outputFileName);
 
    return EXIT_SUCCESS;
}