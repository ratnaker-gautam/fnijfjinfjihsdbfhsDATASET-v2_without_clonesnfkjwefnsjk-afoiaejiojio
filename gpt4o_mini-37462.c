//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 'K'  // Simple key for XOR encryption

void encrypt(char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        data[i] ^= KEY;   // XOR encoding
    }
}

void decrypt(char *data, size_t length) {
    // Since XOR is symmetric, we can use the same function for decrypting
    encrypt(data, length);
}

int read_file(const char *filename, char **buffer, size_t *length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open file for reading");
        return -1;
    }
    
    fseek(file, 0, SEEK_END);
    *length = ftell(file);
    fseek(file, 0, SEEK_SET);

    *buffer = malloc(*length);
    if (!*buffer) {
        perror("Memory allocation failed");
        fclose(file);
        return -1;
    }
    
    fread(*buffer, 1, *length, file);
    fclose(file);
    return 0;
}

int write_file(const char *filename, char *buffer, size_t length) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file for writing");
        return -1;
    }

    fwrite(buffer, 1, length, file);
    fclose(file);
    return 0;
}

void print_usage(const char *program_name) {
    printf("Usage: %s <input_file> <output_file>\n", program_name);
    printf("Encrypt the contents of <input_file> and save to <output_file>.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    char *input_file = argv[1];
    char *output_file = argv[2];
    
    char *buffer;
    size_t length;

    if (read_file(input_file, &buffer, &length) != 0) {
        return EXIT_FAILURE;
    }

    printf("Encrypting file: %s\n", input_file);
    encrypt(buffer, length);
    printf("Writing encrypted data to: %s\n", output_file);

    if (write_file(output_file, buffer, length) != 0) {
        free(buffer);
        return EXIT_FAILURE;
    }

    printf("Encryption complete! File saved to %s\n", output_file);
    free(buffer);
    return EXIT_SUCCESS;
}