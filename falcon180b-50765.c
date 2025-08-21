//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_SIZE 16

// Function to encrypt the file
void encryptFile(FILE* inputFile, FILE* outputFile, char* key) {
    char buffer[1024];
    int bufferSize = 0;
    char keyBuffer[MAX_KEY_SIZE];
    int keyIndex = 0;

    // Read the key from the file
    fread(keyBuffer, 1, MAX_KEY_SIZE, inputFile);
    keyBuffer[MAX_KEY_SIZE - 1] = '\0';

    // Loop through the input file
    while ((bufferSize = fread(buffer, 1, sizeof(buffer), inputFile))!= 0) {
        for (int i = 0; i < bufferSize; i++) {
            buffer[i] ^= keyBuffer[keyIndex % MAX_KEY_SIZE];
            keyIndex++;
        }
        fwrite(buffer, 1, bufferSize, outputFile);
    }
}

// Function to decrypt the file
void decryptFile(FILE* inputFile, FILE* outputFile, char* key) {
    char buffer[1024];
    int bufferSize = 0;
    char keyBuffer[MAX_KEY_SIZE];
    int keyIndex = 0;

    // Read the key from the file
    fread(keyBuffer, 1, MAX_KEY_SIZE, inputFile);
    keyBuffer[MAX_KEY_SIZE - 1] = '\0';

    // Loop through the input file
    while ((bufferSize = fread(buffer, 1, sizeof(buffer), inputFile))!= 0) {
        for (int i = 0; i < bufferSize; i++) {
            buffer[i] ^= keyBuffer[keyIndex % MAX_KEY_SIZE];
            keyIndex++;
        }
        fwrite(buffer, 1, bufferSize, outputFile);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "rb");
    FILE* outputFile = fopen("output.txt", "wb");
    char key[MAX_KEY_SIZE];
    int keySize = 0;

    // Get the key from the user
    printf("Enter the encryption/decryption key: ");
    fgets(key, MAX_KEY_SIZE, stdin);
    keySize = strlen(key);

    // Encrypt the file
    encryptFile(inputFile, outputFile, key);

    // Decrypt the file
    decryptFile(outputFile, inputFile, key);

    // Close the files
    fclose(inputFile);
    fclose(outputFile);

    return 0;
}