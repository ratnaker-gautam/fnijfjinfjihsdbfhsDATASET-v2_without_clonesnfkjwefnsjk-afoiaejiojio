//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define SHIFT 3  // Shift for Caesar Cipher

void encrypt(char *text, int shift) {
    for (int i = 0; text[i] != '\0'; ++i) {
        char current = text[i];
        // Encrypt uppercase letters
        if (current >= 'A' && current <= 'Z') {
            text[i] = (current + shift - 'A') % 26 + 'A';
        }
        // Encrypt lowercase letters
        else if (current >= 'a' && current <= 'z') {
            text[i] = (current + shift - 'a') % 26 + 'a';
        }
    }
}

void decrypt(char *text, int shift) {
    for (int i = 0; text[i] != '\0'; ++i) {
        char current = text[i];
        // Decrypt uppercase letters
        if (current >= 'A' && current <= 'Z') {
            text[i] = (current - shift - 'A' + 26) % 26 + 'A';
        }
        // Decrypt lowercase letters
        else if (current >= 'a' && current <= 'z') {
            text[i] = (current - shift - 'a' + 26) % 26 + 'a';
        }
    }
}

void readFile(const char *filename, char *buffer) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }
    fread(buffer, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);
}

void writeFile(const char *filename, const char *buffer) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%s", buffer);
    fclose(file);
}

int main() {
    char text[MAX_TEXT_LENGTH] = {0};
    printf("Welcome to the Caesar Cipher Encryption Program!\n");

    // Read input from file
    readFile("input.txt", text);
    printf("Original text from file:\n%s\n", text);

    // Encrypt the read text
    encrypt(text, SHIFT);
    printf("Encrypted text:\n%s\n", text);

    // Write encrypted text to a file
    writeFile("encrypted.txt", text);
    printf("Encrypted text written to 'encrypted.txt'\n");

    // Prepare for decryption
    char encryptedText[MAX_TEXT_LENGTH] = {0};
    readFile("encrypted.txt", encryptedText);
    printf("Encrypted text read back from file:\n%s\n", encryptedText);

    // Decrypt the text
    decrypt(encryptedText, SHIFT);
    printf("Decrypted text:\n%s\n", encryptedText);

    // Write decrypted text to a file
    writeFile("decrypted.txt", encryptedText);
    printf("Decrypted text written to 'decrypted.txt'\n");

    return 0;
}