//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_SIZE 1024

// Function prototypes
char *generate_key(int length);
void encrypt(const char *plaintext, const char *key, char *ciphertext);
void decrypt(const char *ciphertext, const char *key, char *plaintext);
void display_results(const char *label, const char *data);
void log_to_file(const char *filename, const char *data);

int main() {
    char plaintext[MAX_INPUT_SIZE];
    char key[MAX_INPUT_SIZE];
    char ciphertext[MAX_INPUT_SIZE];
    char decryptedtext[MAX_INPUT_SIZE];

    // Seed the random number generator
    srand(time(NULL));

    // Display introduction
    printf("Statistical Encryption Program\n");
    printf("This program encrypts and decrypts text using a simple key-based method.\n");

    // Get plaintext input from user
    printf("Enter the plaintext to encrypt (max %d characters): ", MAX_INPUT_SIZE - 1);
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0'; // Remove newline character

    // Generate a random key
    int key_length = strlen(plaintext);
    char *generated_key = generate_key(key_length);
    strcpy(key, generated_key);
    free(generated_key); // Free allocated memory

    // Encrypt the plaintext
    encrypt(plaintext, key, ciphertext);
    display_results("Ciphertext", ciphertext);

    // Decrypt the ciphertext
    decrypt(ciphertext, key, decryptedtext);
    display_results("Decrypted Text", decryptedtext);

    // Log results to a file
    log_to_file("encryption_log.txt", ciphertext);
    printf("Encryption results logged to 'encryption_log.txt'.\n");

    return 0;
}

// Generate a random key of specified length
char *generate_key(int length) {
    char *key = malloc(length + 1);
    if (key == NULL) {
        perror("Failed to allocate memory for key");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < length; i++) {
        key[i] = (char)(rand() % 256); // Random byte values
    }
    key[length] = '\0'; // Null-terminate the key
    
    return key;
}

// Encrypt plaintext using the key
void encrypt(const char *plaintext, const char *key, char *ciphertext) {
    int length = strlen(plaintext);
    for (int i = 0; i < length; i++) {
        ciphertext[i] = plaintext[i] ^ key[i]; // XOR operation
    }
    ciphertext[length] = '\0'; // Null-terminate the ciphertext
}

// Decrypt ciphertext using the key
void decrypt(const char *ciphertext, const char *key, char *plaintext) {
    int length = strlen(ciphertext);
    for (int i = 0; i < length; i++) {
        plaintext[i] = ciphertext[i] ^ key[i]; // XOR operation (same as encryption)
    }
    plaintext[length] = '\0'; // Null-terminate the plaintext
}

// Display results
void display_results(const char *label, const char *data) {
    printf("%s: %s\n", label, data);
}

// Log encrypted data to a file
void log_to_file(const char *filename, const char *data) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }
    fprintf(file, "Ciphertext: %s\n", data);
    fclose(file);
}