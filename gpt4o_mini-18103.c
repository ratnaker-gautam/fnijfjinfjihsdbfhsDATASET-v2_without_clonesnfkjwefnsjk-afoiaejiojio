//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>

/* Function to generate a pseudo-random key */
void generateKey(char *key, int length) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < length; i++) {
        key[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    key[length] = '\0'; // Null-terminate the string
}

/* Function to encrypt the file */
void encryptFile(const char *inputFile, const char *outputFile, const char *key, int keyLength) {
    FILE *input = fopen(inputFile, "rb");
    if (!input) {
        perror("Could not open input file");
        exit(EXIT_FAILURE);
    }

    FILE *output = fopen(outputFile, "wb");
    if (!output) {
        perror("Could not open output file");
        fclose(input);
        exit(EXIT_FAILURE);
    }

    char buffer[256];
    size_t bytesRead;
    size_t keyIndex = 0;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), input)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            buffer[i] ^= key[keyIndex]; // XOR encryption
            keyIndex = (keyIndex + 1) % keyLength; // Loop through the key
        }
        fwrite(buffer, 1, bytesRead, output);
    }

    fclose(input);
    fclose(output);
}

/* Function to decrypt the file */
void decryptFile(const char *inputFile, const char *outputFile, const char *key, int keyLength) {
    encryptFile(inputFile, outputFile, key, keyLength); // Symmetrical operation
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <encrypt/decrypt> <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    srand(time(NULL)); // Seed the random number generator

    char key[16]; // Define key length to be 16
    generateKey(key, sizeof(key) - 1); // Generate the key

    printf("Generated Key: %s\n", key); // Display the random key

    if (strcmp(argv[1], "encrypt") == 0) {
        encryptFile(argv[2], argv[3], key, sizeof(key) - 1);
        printf("File '%s' has been encrypted and saved as '%s'.\n", argv[2], argv[3]);
    } else if (strcmp(argv[1], "decrypt") == 0) {
        decryptFile(argv[2], argv[3], key, sizeof(key) - 1);
        printf("File '%s' has been decrypted and saved as '%s'.\n", argv[2], argv[3]);
    } else {
        fprintf(stderr, "Invalid operation. Use 'encrypt' or 'decrypt'.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}