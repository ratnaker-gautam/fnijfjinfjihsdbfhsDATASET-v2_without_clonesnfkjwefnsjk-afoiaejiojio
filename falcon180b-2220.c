//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "RomeoAndJuliet"
#define BLOCK_SIZE 8

// Function to encrypt the file
void encryptFile(FILE *inputFile, FILE *outputFile) {
    char inputBuffer[BLOCK_SIZE];
    char outputBuffer[BLOCK_SIZE + 1];
    int i;

    // Read the input file in blocks
    while (fread(inputBuffer, 1, BLOCK_SIZE, inputFile) > 0) {
        // Encrypt the block
        for (i = 0; i < BLOCK_SIZE; i++) {
            outputBuffer[i] = inputBuffer[i] ^ KEY[i % strlen(KEY)];
        }

        // Write the encrypted block to the output file
        fwrite(outputBuffer, 1, BLOCK_SIZE, outputFile);
    }
}

// Function to decrypt the file
void decryptFile(FILE *inputFile, FILE *outputFile) {
    char inputBuffer[BLOCK_SIZE];
    char outputBuffer[BLOCK_SIZE + 1];
    int i;

    // Read the input file in blocks
    while (fread(inputBuffer, 1, BLOCK_SIZE, inputFile) > 0) {
        // Decrypt the block
        for (i = 0; i < BLOCK_SIZE; i++) {
            outputBuffer[i] = inputBuffer[i] ^ KEY[i % strlen(KEY)];
        }

        // Write the decrypted block to the output file
        fwrite(outputBuffer, 1, BLOCK_SIZE, outputFile);
    }
}

int main() {
    FILE *inputFile, *outputFile;

    // Open the input file for reading
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Open the output file for writing
    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        fclose(inputFile);
        return 1;
    }

    // Encrypt the file
    encryptFile(inputFile, outputFile);

    // Close the files
    fclose(inputFile);
    fclose(outputFile);

    printf("File encrypted successfully.\n");

    return 0;
}