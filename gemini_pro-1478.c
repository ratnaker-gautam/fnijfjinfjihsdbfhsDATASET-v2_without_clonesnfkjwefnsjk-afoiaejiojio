//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our cheerful encryption key
const char *KEY = "L0v3_C0d1ng!";

// Encrypt a file
void encrypt(char *filename) {
    // Open the file in read mode
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Couldn't open the file!\n");
        return;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    // Read the file into a buffer
    char *buffer = malloc(file_size + 1);
    fread(buffer, file_size, 1, file);
    fclose(file);

    // Encrypt the buffer
    for (long i = 0; i < file_size; i++) {
        buffer[i] ^= KEY[i % strlen(KEY)];
    }

    // Write the encrypted buffer to a new file
    char *encrypted_filename = malloc(strlen(filename) + 5);
    strcpy(encrypted_filename, filename);
    strcat(encrypted_filename, ".enc");
    FILE *encrypted_file = fopen(encrypted_filename, "w");
    fwrite(buffer, file_size, 1, encrypted_file);
    fclose(encrypted_file);

    // Free the allocated memory
    free(buffer);
    free(encrypted_filename);

    printf("Yay! %s has been encrypted.\n", filename);
}

// Decrypt a file
void decrypt(char *filename) {
    // Open the file in read mode
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Couldn't open the file!\n");
        return;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    // Read the file into a buffer
    char *buffer = malloc(file_size + 1);
    fread(buffer, file_size, 1, file);
    fclose(file);

    // Decrypt the buffer
    for (long i = 0; i < file_size; i++) {
        buffer[i] ^= KEY[i % strlen(KEY)];
    }

    // Write the decrypted buffer to a new file
    char *decrypted_filename = malloc(strlen(filename) - 4);
    strncpy(decrypted_filename, filename, strlen(filename) - 4);
    FILE *decrypted_file = fopen(decrypted_filename, "w");
    fwrite(buffer, file_size, 1, decrypted_file);
    fclose(decrypted_file);

    // Free the allocated memory
    free(buffer);
    free(decrypted_filename);

    printf("Hurray! %s has been decrypted.\n", filename);
}

// Print the help message
void help() {
    printf("Usage: file_encryptor [-e | -d] <filename>\n");
    printf("Options:\n");
    printf("  -e: Encrypt the specified file.\n");
    printf("  -d: Decrypt the specified file.\n");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        help();
        return 1;
    }

    if (strcmp(argv[1], "-e") == 0) {
        encrypt(argv[2]);
    } else if (strcmp(argv[1], "-d") == 0) {
        decrypt(argv[2]);
    } else {
        help();
        return 1;
    }

    return 0;
}