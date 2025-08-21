//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

// Function to encrypt a file using XOR encryption
int encrypt_file(char *input_file, char *output_file, char *key) {
    // Open the input file
    FILE *input = fopen(input_file, "rb");
    if (input == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Open the output file
    FILE *output = fopen(output_file, "wb");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(input);
        return EXIT_FAILURE;
    }

    // Get the key length
    int key_len = strlen(key);

    // Encrypt the file
    char buffer[1024];
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), input)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] ^= key[i % key_len];
        }
        fwrite(buffer, 1, bytes_read, output);
    }

    // Close the files
    fclose(input);
    fclose(output);

    return EXIT_SUCCESS;
}

// Function to decrypt a file using XOR encryption
int decrypt_file(char *input_file, char *output_file, char *key) {
    // Open the input file
    FILE *input = fopen(input_file, "rb");
    if (input == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Open the output file
    FILE *output = fopen(output_file, "wb");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(input);
        return EXIT_FAILURE;
    }

    // Get the key length
    int key_len = strlen(key);

    // Decrypt the file
    char buffer[1024];
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), input)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] ^= key[i % key_len];
        }
        fwrite(buffer, 1, bytes_read, output);
    }

    // Close the files
    fclose(input);
    fclose(output);

    return EXIT_SUCCESS;
}

int main() {
    // Input file name
    char *input_file = "input.txt";

    // Output file name
    char *output_file = "output.txt";

    // Encryption key
    char *key = "my_secret_key";

    // Encrypt the file
    if (encrypt_file(input_file, output_file, key) != EXIT_SUCCESS) {
        fprintf(stderr, "Error encrypting file\n");
        return EXIT_FAILURE;
    }

    // Decrypt the file
    if (decrypt_file(output_file, input_file, key) != EXIT_SUCCESS) {
        fprintf(stderr, "Error decrypting file\n");
        return EXIT_FAILURE;
    }

    printf("File encrypted and decrypted successfully\n");

    return EXIT_SUCCESS;
}