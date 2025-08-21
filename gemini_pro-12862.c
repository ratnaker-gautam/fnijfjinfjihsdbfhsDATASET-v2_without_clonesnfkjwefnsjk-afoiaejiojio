//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Define the encryption key
#define ENCRYPTION_KEY "This is a secret key"

// Define the encryption function
uint8_t encrypt_byte(uint8_t byte) {
    return byte ^ ENCRYPTION_KEY[byte % strlen(ENCRYPTION_KEY)];
}

// Define the decryption function
uint8_t decrypt_byte(uint8_t byte) {
    return byte ^ ENCRYPTION_KEY[byte % strlen(ENCRYPTION_KEY)];
}

// Define the main function
int main(int argc, char **argv) {
    // Check if the user has provided a filename
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *file = fopen(argv[1], "rb+");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    // Allocate a buffer to hold the file contents
    uint8_t *buffer = malloc(file_size);
    if (buffer == NULL) {
        perror("Error allocating buffer");
        fclose(file);
        return 1;
    }

    // Read the file contents into the buffer
    if (fread(buffer, 1, file_size, file) != file_size) {
        perror("Error reading file");
        fclose(file);
        free(buffer);
        return 1;
    }

    // Encrypt the file contents
    for (long i = 0; i < file_size; i++) {
        buffer[i] = encrypt_byte(buffer[i]);
    }

    // Write the encrypted file contents back to the file
    if (fwrite(buffer, 1, file_size, file) != file_size) {
        perror("Error writing file");
        fclose(file);
        free(buffer);
        return 1;
    }

    // Close the file
    fclose(file);
    free(buffer);

    return 0;
}