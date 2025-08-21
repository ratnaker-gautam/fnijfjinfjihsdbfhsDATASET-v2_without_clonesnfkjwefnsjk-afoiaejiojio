//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to encrypt a string using a simple XOR cipher
char *encrypt(char *plaintext, char *key) {
    int keylen = strlen(key);
    int plaintextlen = strlen(plaintext);
    char *ciphertext = malloc(plaintextlen + 1);

    for (int i = 0; i < plaintextlen; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % keylen];
    }

    ciphertext[plaintextlen] = '\0';
    return ciphertext;
}

// Function to decrypt a string using a simple XOR cipher
char *decrypt(char *ciphertext, char *key) {
    int keylen = strlen(key);
    int ciphertextlen = strlen(ciphertext);
    char *plaintext = malloc(ciphertextlen + 1);

    for (int i = 0; i < ciphertextlen; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % keylen];
    }

    plaintext[ciphertextlen] = '\0';
    return plaintext;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random encryption key
    char key[BUFFER_SIZE];
    for (int i = 0; i < BUFFER_SIZE; i++) {
        key[i] = rand() % 256;
    }

    // Prompt the user for the file to be backed up
    char filepath[BUFFER_SIZE];
    printf("Enter the file to be backed up: ");
    scanf("%s", filepath);

    // Read the file into a buffer
    FILE *file = fopen(filepath, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    int filesize = ftell(file);
    rewind(file);

    char *buffer = malloc(filesize);
    fread(buffer, 1, filesize, file);
    fclose(file);

    // Encrypt the buffer
    char *ciphertext = encrypt(buffer, key);
    free(buffer);

    // Prompt the user for the backup file name
    char backupfile[BUFFER_SIZE];
    printf("Enter the backup file name: ");
    scanf("%s", backupfile);

    // Write the encrypted data to the backup file
    file = fopen(backupfile, "wb");
    if (file == NULL) {
        perror("Error opening backup file");
        return EXIT_FAILURE;
    }

    fwrite(ciphertext, 1, filesize, file);
    fclose(file);

    // Print the encryption key to the screen
    printf("Encryption key: %s\n", key);

    // Destroy the encryption key
    memset(key, 0, BUFFER_SIZE);

    printf("Backup complete.\n");

    return EXIT_SUCCESS;
}