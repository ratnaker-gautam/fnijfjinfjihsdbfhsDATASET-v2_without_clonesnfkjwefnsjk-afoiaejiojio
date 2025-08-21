//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define ALPHABET_SIZE 26

void generate_substitution_key(char *key);
void encrypt(const char *plaintext, const char *key, char *ciphertext);
void decrypt(const char *ciphertext, const char *key, char *plaintext);
void write_to_file(const char *filename, const char *content);
void read_from_file(const char *filename, char *buffer);

int main() {
    char substitution_key[ALPHABET_SIZE + 1];
    char plaintext[MAX_BUFFER] = {0};
    char ciphertext[MAX_BUFFER] = {0};
    
    // Generate a random substitution key
    generate_substitution_key(substitution_key);
    
    // Display the key
    printf("Substitution Key: %s\n", substitution_key);
    
    // Get user input
    printf("Enter plaintext: ");
    fgets(plaintext, MAX_BUFFER, stdin);
    plaintext[strcspn(plaintext, "\n")] = 0;  // Remove trailing newline

    // Encrypt the plaintext
    encrypt(plaintext, substitution_key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    
    // Write ciphertext to file
    write_to_file("ciphertext.txt", ciphertext);
    
    // Read ciphertext from file
    char read_buffer[MAX_BUFFER] = {0};
    read_from_file("ciphertext.txt", read_buffer);
    printf("Read from file: %s\n", read_buffer);
    
    // Decrypt the ciphertext
    char decrypted_text[MAX_BUFFER] = {0};
    decrypt(read_buffer, substitution_key, decrypted_text);
    printf("Decrypted Text: %s\n", decrypted_text);
    
    return 0;
}

void generate_substitution_key(char *key) {
    int i;
    int used[ALPHABET_SIZE] = {0};
    char random_char;

    // Initialize the key to an identity mapping
    for (i = 0; i < ALPHABET_SIZE; i++) {
        key[i] = 'A' + i;
    }
    key[ALPHABET_SIZE] = '\0';

    // Shuffle the key randomly for substitution
    for (i = ALPHABET_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        // Swap characters
        char temp = key[i];
        key[i] = key[j];
        key[j] = temp;
    }
}

void encrypt(const char *plaintext, const char *key, char *ciphertext) {
    int i;
    for (i = 0; plaintext[i] != '\0'; i++) {
        if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            ciphertext[i] = key[plaintext[i] - 'A'];
        } else if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            ciphertext[i] = key[plaintext[i] - 'a'] + ('a' - 'A');
        } else {
            ciphertext[i] = plaintext[i];  // Preserve non-alphabetic characters
        }
    }
    ciphertext[i] = '\0'; // Null terminate the ciphertext
}

void decrypt(const char *ciphertext, const char *key, char *plaintext) {
    int i;
    for (i = 0; ciphertext[i] != '\0'; i++) {
        char *pos;
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            pos = strchr(key, ciphertext[i]);
            plaintext[i] = 'A' + (pos - key);
        } else if (ciphertext[i] >= 'a' && ciphertext[i] <= 'z') {
            pos = strchr(key, ciphertext[i] - ('a' - 'A'));
            plaintext[i] = 'a' + (pos - key);
        } else {
            plaintext[i] = ciphertext[i];  // Preserve non-alphabetic characters
        }
    }
    plaintext[i] = '\0'; // Null terminate the plaintext
}

void write_to_file(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file for writing");
        exit(EXIT_FAILURE);
    }
    fputs(content, file);
    fclose(file);
}

void read_from_file(const char *filename, char *buffer) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file for reading");
        exit(EXIT_FAILURE);
    }
    fgets(buffer, MAX_BUFFER, file);
    fclose(file);
}