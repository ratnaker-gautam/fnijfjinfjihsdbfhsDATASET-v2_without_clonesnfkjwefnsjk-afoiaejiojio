//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the encryption key
#define KEY 0x1234

// Function to encrypt a file
void encrypt_file(const char *filename) {
    // Open the file in read mode
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    // Allocate a buffer to store the encrypted data
    unsigned char *encrypted_data = malloc(file_size);
    if (!encrypted_data) {
        perror("Error allocating memory");
        fclose(fp);
        exit(1);
    }

    // Read the data from the file
    fread(encrypted_data, 1, file_size, fp);
    fclose(fp);

    // Encrypt the data using the XOR operator
    for (long i = 0; i < file_size; i++) {
        encrypted_data[i] ^= KEY;
    }

    // Open the file in write mode
    fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error opening file");
        free(encrypted_data);
        exit(1);
    }

    // Write the encrypted data to the file
    fwrite(encrypted_data, 1, file_size, fp);
    fclose(fp);

    // Free the allocated memory
    free(encrypted_data);
}

// Function to decrypt a file
void decrypt_file(const char *filename) {
    // Open the file in read mode
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    // Allocate a buffer to store the decrypted data
    unsigned char *decrypted_data = malloc(file_size);
    if (!decrypted_data) {
        perror("Error allocating memory");
        fclose(fp);
        exit(1);
    }

    // Read the data from the file
    fread(decrypted_data, 1, file_size, fp);
    fclose(fp);

    // Decrypt the data using the XOR operator
    for (long i = 0; i < file_size; i++) {
        decrypted_data[i] ^= KEY;
    }

    // Open the file in write mode
    fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error opening file");
        free(decrypted_data);
        exit(1);
    }

    // Write the decrypted data to the file
    fwrite(decrypted_data, 1, file_size, fp);
    fclose(fp);

    // Free the allocated memory
    free(decrypted_data);
}

int main(int argc, char **argv) {
    // Check if the user provided a filename
    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    // Get the filename from the command line
    const char *filename = argv[1];

    // Encrypt the file
    encrypt_file(filename);

    // Decrypt the file
    decrypt_file(filename);

    return 0;
}