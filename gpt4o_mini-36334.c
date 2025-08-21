//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 'K'  // Example key for XOR encryption

void encryptDecrypt(FILE *inputFile, FILE *outputFile) {
    int ch;
    while ((ch = fgetc(inputFile)) != EOF) {
        fputc(ch ^ KEY, outputFile);  // XOR encryption
    }
}

// Function to encrypt a file
void encryptFile(const char *inputFileName, const char *outputFileName) {
    FILE *inputFile = fopen(inputFileName, "rb");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return;
    }
    FILE *outputFile = fopen(outputFileName, "wb");
    if (outputFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        return;
    }
    encryptDecrypt(inputFile, outputFile);
    printf("File \"%s\" has been encrypted to \"%s\"\n", inputFileName, outputFileName);
    fclose(inputFile);
    fclose(outputFile);
}

// Function to decrypt a file
void decryptFile(const char *inputFileName, const char *outputFileName) {
    FILE *inputFile = fopen(inputFileName, "rb");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return;
    }
    FILE *outputFile = fopen(outputFileName, "wb");
    if (outputFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        return;
    }
    encryptDecrypt(inputFile, outputFile);
    printf("File \"%s\" has been decrypted to \"%s\"\n", inputFileName, outputFileName);
    fclose(inputFile);
    fclose(outputFile);
}

// Read file name from user
void getString(char *str, int length) {
    printf("Enter the file name: ");
    fgets(str, length, stdin);
    str[strcspn(str, "\n")] = 0;  // Remove newline character
}

int main() {
    char inputFileName[256];
    char encryptedFileName[256];
    char decryptedFileName[256];

    printf("Welcome to the Super Cool File Encryptor!!\n");
    printf("**************************************\n");

    // Get the file to encrypt
    getString(inputFileName, sizeof(inputFileName));

    snprintf(encryptedFileName, sizeof(encryptedFileName), "%s.enc", inputFileName);
    
    // Encrypt the file
    encryptFile(inputFileName, encryptedFileName);

    // Get the encrypted file to decrypt
    snprintf(decryptedFileName, sizeof(decryptedFileName), "%s.dec", inputFileName);
    
    // Decrypt the file
    decryptFile(encryptedFileName, decryptedFileName);

    // Success message
    printf("Encryption and Decryption completed successfully!\n");
    
    return 0;  // Exit the program
}