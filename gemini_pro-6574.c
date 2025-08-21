//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// XOR encryption/decryption key
#define KEY 0x42

// Function to encrypt a file
void encrypt(char *filename) {
    // Open the file in read-write mode
    FILE *file = fopen(filename, "r+b");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    rewind(file);

    // Allocate a buffer to hold the encrypted file
    char *encrypted_file = malloc(filesize);
    if (encrypted_file == NULL) {
        perror("Error allocating memory");
        fclose(file);
        exit(1);
    }

    // Read the file into the buffer
    fread(encrypted_file, filesize, 1, file);

    // Encrypt the file using XOR encryption
    for (long i = 0; i < filesize; i++) {
        encrypted_file[i] ^= KEY;
    }

    // Write the encrypted file back to disk
    rewind(file);
    fwrite(encrypted_file, filesize, 1, file);

    // Close the file
    fclose(file);

    // Free the allocated memory
    free(encrypted_file);
}

// Function to decrypt a file
void decrypt(char *filename) {
    // Open the file in read-write mode
    FILE *file = fopen(filename, "r+b");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    rewind(file);

    // Allocate a buffer to hold the decrypted file
    char *decrypted_file = malloc(filesize);
    if (decrypted_file == NULL) {
        perror("Error allocating memory");
        fclose(file);
        exit(1);
    }

    // Read the file into the buffer
    fread(decrypted_file, filesize, 1, file);

    // Decrypt the file using XOR encryption
    for (long i = 0; i < filesize; i++) {
        decrypted_file[i] ^= KEY;
    }

    // Write the decrypted file back to disk
    rewind(file);
    fwrite(decrypted_file, filesize, 1, file);

    // Close the file
    fclose(file);

    // Free the allocated memory
    free(decrypted_file);
}

int main(int argc, char **argv) {
    // Check if the user has specified a filename
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Get the filename from the user
    char *filename = argv[1];

    // Encrypt the file
    encrypt(filename);

    // Decrypt the file
    decrypt(filename);

    return 0;
}