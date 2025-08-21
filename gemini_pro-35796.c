//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Encrypts a file using a key
void encryptFile(char *fileName, char *key) {
    // Open the file in binary mode
    FILE *file = fopen(fileName, "rb");
    if (file == NULL) {
        printf("Error opening file %s\n", fileName);
        return;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    // Allocate memory for the encrypted file
    unsigned char *encryptedFile = malloc(fileSize);
    if (encryptedFile == NULL) {
        printf("Error allocating memory for encrypted file\n");
        fclose(file);
        return;
    }

    // Encrypt the file
    int keyLen = strlen(key);
    for (long i = 0; i < fileSize; i++) {
        unsigned char byte = fgetc(file);
        encryptedFile[i] = byte ^ key[i % keyLen];
    }

    // Close the file
    fclose(file);

    // Open the encrypted file in binary mode
    FILE *encryptedFileHandle = fopen("encrypted.bin", "wb");
    if (encryptedFileHandle == NULL) {
        printf("Error opening encrypted file\n");
        free(encryptedFile);
        return;
    }

    // Write the encrypted file to disk
    fwrite(encryptedFile, 1, fileSize, encryptedFileHandle);

    // Close the encrypted file
    fclose(encryptedFileHandle);

    // Free the memory allocated for the encrypted file
    free(encryptedFile);

    printf("File encrypted successfully\n");
}

// Decrypts a file using a key
void decryptFile(char *fileName, char *key) {
    // Open the file in binary mode
    FILE *file = fopen(fileName, "rb");
    if (file == NULL) {
        printf("Error opening file %s\n", fileName);
        return;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    // Allocate memory for the decrypted file
    unsigned char *decryptedFile = malloc(fileSize);
    if (decryptedFile == NULL) {
        printf("Error allocating memory for decrypted file\n");
        fclose(file);
        return;
    }

    // Decrypt the file
    int keyLen = strlen(key);
    for (long i = 0; i < fileSize; i++) {
        unsigned char byte = fgetc(file);
        decryptedFile[i] = byte ^ key[i % keyLen];
    }

    // Close the file
    fclose(file);

    // Open the decrypted file in binary mode
    FILE *decryptedFileHandle = fopen("decrypted.bin", "wb");
    if (decryptedFileHandle == NULL) {
        printf("Error opening decrypted file\n");
        free(decryptedFile);
        return;
    }

    // Write the decrypted file to disk
    fwrite(decryptedFile, 1, fileSize, decryptedFileHandle);

    // Close the decrypted file
    fclose(decryptedFileHandle);

    // Free the memory allocated for the decrypted file
    free(decryptedFile);

    printf("File decrypted successfully\n");
}

int main() {
    char fileName[] = "secret.txt";
    char key[] = "mySecret";

    // Encrypt the file
    encryptFile(fileName, key);

    // Decrypt the file
    decryptFile("encrypted.bin", key);

    return 0;
}