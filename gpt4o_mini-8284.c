//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16  // AES key size for AES-128
#define BUFFER_SIZE 1024

// Function to perform XOR encryption/decryption
void xor_encrypt_decrypt(const char *input, const char *key, char *output, size_t length) {
    for (size_t i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % KEY_LENGTH];
    }
}

// Function to read data from a file
size_t read_file(const char *filename, char *buffer) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("File opening failed");
        return 0;
    }
    size_t bytesRead = fread(buffer, 1, BUFFER_SIZE, file);
    fclose(file);
    return bytesRead;
}

// Function to write data to a file
void write_file(const char *filename, const char *buffer, size_t length) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("File opening failed");
        return;
    }
    fwrite(buffer, 1, length, file);
    fclose(file);
}

// Function to prompt user for a password
void prompt_password(char *password, size_t length) {
    printf("Enter encryption key (16 characters): ");
    fgets(password, length, stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character
}

// Main program function
int main() {
    char input_filename[256], output_filename[256];
    char key[KEY_LENGTH + 1] = {0};
    char buffer[BUFFER_SIZE] = {0};
    char encrypted[BUFFER_SIZE] = {0};
    char decrypted[BUFFER_SIZE] = {0};

    printf("Welcome to the XOR Encryption Program!\n");

    // Prompt for input filename
    printf("Enter the name of the file to encrypt: ");
    fgets(input_filename, sizeof(input_filename), stdin);
    input_filename[strcspn(input_filename, "\n")] = 0; // Remove newline character

    // Prompt for output filename
    printf("Enter the name of the output file: ");
    fgets(output_filename, sizeof(output_filename), stdin);
    output_filename[strcspn(output_filename, "\n")] = 0; // Remove newline character

    // Prompt for encryption key
    prompt_password(key, sizeof(key));

    // Read the input file
    size_t bytesRead = read_file(input_filename, buffer);
    if (bytesRead == 0) {
        fprintf(stderr, "Failed to read input file.\n");
        return EXIT_FAILURE;
    }

    // Encrypt the data
    xor_encrypt_decrypt(buffer, key, encrypted, bytesRead);
    write_file(output_filename, encrypted, bytesRead);
    printf("Encryption complete! Output written to %s\n", output_filename);

    // Now for demonstration, decrypt the data back
    printf("Decrypting the file for verification...\n");
    char decrypted_output_filename[256];
    snprintf(decrypted_output_filename, sizeof(decrypted_output_filename), "decrypted_%s", output_filename);
    xor_encrypt_decrypt(encrypted, key, decrypted, bytesRead);
    write_file(decrypted_output_filename, decrypted, bytesRead);
    printf("Decryption complete! Output written to %s\n", decrypted_output_filename);

    return EXIT_SUCCESS;
}