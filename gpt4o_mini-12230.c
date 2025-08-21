//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 128

// Function to generate a random key based on current time
void generateKey(char* key, int length) {
    srand(time(NULL)); // seed for randomness
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 256; // random byte value
    }
}

// Simple XOR encryption and decryption
void encryptDecrypt(char* input, char* output, char* key, int length) {
    for (int i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % MAX_LEN];
    }
}

// Function to simulate the desolation of humanity - display a warning
void displayWarning() {
    printf("=======================================\n");
    printf("** WARNING: POST-APOCALYPTIC ZONE! **\n");
    printf("** Proceed with caution - data is vital! **\n");
    printf("=======================================\n");
}

// Function to gather user input securely
void getUserInput(char* buffer, size_t size) {
    printf("Enter your data for secure transmission:\n");
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove the trailing newline
}

int main() {
    char key[MAX_LEN];      // Encryption key
    char input[MAX_LEN];    // User input
    char encrypted[MAX_LEN]; // Encrypted data
    char decrypted[MAX_LEN]; // Decrypted data

    // Displaying a warning
    displayWarning();

    // Gather user input
    getUserInput(input, MAX_LEN);
    
    // Generate a random key
    generateKey(key, MAX_LEN);

    // Calculate input length
    int length = strlen(input);
    
    // Processing encryption
    encryptDecrypt(input, encrypted, key, length);
    encrypted[length] = '\0'; // Null terminate the encrypted string

    // Display encrypted result
    printf("Encrypted Data:\n");
    for (int i = 0; i < length; i++) {
        printf("%02x ", (unsigned char)encrypted[i]);
    }
    printf("\n");

    // Decrypt the data
    encryptDecrypt(encrypted, decrypted, key, length);
    decrypted[length] = '\0'; // Null terminate the decrypted string

    // Display decrypted result
    printf("Decrypted Data:\n%s\n", decrypted);

    // Display the original encryption key as hex
    printf("Encryption Key:\n");
    for (int i = 0; i < MAX_LEN; i++) {
        printf("%02x ", (unsigned char)key[i]);
    }
    printf("\n");

    return 0;
}