//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
void encryptFile(const char *filename, const char *key);
void decryptFile(const char *filename, const char *key);
void handleFileError(FILE *file, const char *filename);
void xorEncryptDecrypt(FILE *inputFile, FILE *outputFile, const char *key, size_t keyLength);

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <encrypt|decrypt> <filename> <key>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *operation = argv[1];
    const char *filename = argv[2];
    const char *key = argv[3];

    if (strcmp(operation, "encrypt") == 0) {
        encryptFile(filename, key);
    } else if (strcmp(operation, "decrypt") == 0) {
        decryptFile(filename, key);
    } else {
        fprintf(stderr, "Invalid operation. Use 'encrypt' or 'decrypt'.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void encryptFile(const char *filename, const char *key) {
    FILE *inputFile = fopen(filename, "rb");
    handleFileError(inputFile, filename);
  
    char outputFilename[strlen(filename) + 5]; // .enc extension
    snprintf(outputFilename, sizeof(outputFilename), "%s.enc", filename);
    
    FILE *outputFile = fopen(outputFilename, "wb");
    handleFileError(outputFile, outputFilename);
  
    size_t keyLength = strlen(key);
    xorEncryptDecrypt(inputFile, outputFile, key, keyLength);
  
    fclose(inputFile);
    fclose(outputFile);
  
    printf("File \"%s\" encrypted successfully to \"%s\".\n", filename, outputFilename);
}

void decryptFile(const char *filename, const char *key) {
    FILE *inputFile = fopen(filename, "rb");
    handleFileError(inputFile, filename);

    char outputFilename[strlen(filename) - 4]; // Remove .enc extension
    strncpy(outputFilename, filename, strlen(filename) - 4);
    outputFilename[strlen(filename) - 4] = '\0'; // Null terminate

    FILE *outputFile = fopen(outputFilename, "wb");
    handleFileError(outputFile, outputFilename);

    size_t keyLength = strlen(key);
    xorEncryptDecrypt(inputFile, outputFile, key, keyLength);

    fclose(inputFile);
    fclose(outputFile);
  
    printf("File \"%s\" decrypted successfully to \"%s\".\n", filename, outputFilename);
}

void handleFileError(FILE *file, const char *filename) {
    if (!file) {
        perror("Error opening file");
        fprintf(stderr, "File: %s\n", filename);
        exit(EXIT_FAILURE);
    }
}

void xorEncryptDecrypt(FILE *inputFile, FILE *outputFile, const char *key, size_t keyLength) {
    int currentChar;
    size_t index = 0;

    while ((currentChar = fgetc(inputFile)) != EOF) {
        // XOR encryption/decryption
        char encryptedChar = currentChar ^ key[index % keyLength];
        fputc(encryptedChar, outputFile);
        index++;
    }
}