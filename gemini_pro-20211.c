//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt a file using XOR encryption
void encryptFile(FILE *inputFile, FILE *outputFile, char *key) {
    int keyLen = strlen(key);
    char ch;
    int i = 0;

    // Read each character from the input file
    while ((ch = fgetc(inputFile)) != EOF) {
        // XOR the character with the corresponding key character
        ch = ch ^ key[i % keyLen];

        // Write the encrypted character to the output file
        fputc(ch, outputFile);

        // Increment the key index
        i++;
    }
}

// Function to decrypt a file using XOR encryption
void decryptFile(FILE *inputFile, FILE *outputFile, char *key) {
    int keyLen = strlen(key);
    char ch;
    int i = 0;

    // Read each character from the input file
    while ((ch = fgetc(inputFile)) != EOF) {
        // XOR the character with the corresponding key character
        ch = ch ^ key[i % keyLen];

        // Write the decrypted character to the output file
        fputc(ch, outputFile);

        // Increment the key index
        i++;
    }
}

int main() {
    // Define the input and output file names
    char inputFile[] = "input.txt";
    char outputFile[] = "encrypted.txt";
    char decryptedFile[] = "decrypted.txt";

    // Define the encryption/decryption key
    char key[] = "mysecretkey";

    // Open the input file in read mode
    FILE *inputFilePtr = fopen(inputFile, "r");
    if (inputFilePtr == NULL) {
        printf("Error opening input file!\n");
        return -1;
    }

    // Open the output file in write mode
    FILE *outputFilePtr = fopen(outputFile, "w");
    if (outputFilePtr == NULL) {
        printf("Error opening output file!\n");
        fclose(inputFilePtr);
        return -1;
    }

    // Encrypt the input file using the XOR encryption method
    encryptFile(inputFilePtr, outputFilePtr, key);

    // Close the input and output files
    fclose(inputFilePtr);
    fclose(outputFilePtr);

    // Open the encrypted file in read mode
    FILE *encryptedFilePtr = fopen(outputFile, "r");
    if (encryptedFilePtr == NULL) {
        printf("Error opening encrypted file!\n");
        return -1;
    }

    // Open the decrypted file in write mode
    FILE *decryptedFilePtr = fopen(decryptedFile, "w");
    if (decryptedFilePtr == NULL) {
        printf("Error opening decrypted file!\n");
        fclose(encryptedFilePtr);
        return -1;
    }

    // Decrypt the encrypted file using the XOR encryption method
    decryptFile(encryptedFilePtr, decryptedFilePtr, key);

    // Close the encrypted and decrypted files
    fclose(encryptedFilePtr);
    fclose(decryptedFilePtr);

    printf("File encrypted and decrypted successfully!\n");

    return 0;
}