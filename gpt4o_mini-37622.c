//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void generate_key(const char *key, int key_length, int key_table[]);
void encrypt(const char *message, const int key_table[], char *encrypted_message, int message_length);
void decrypt(const char *encrypted_message, const int key_table[], char *decrypted_message, int message_length);
void display_message(const char *message);

// Constants
#define MAX_SIZE 256

int main() {
    // Key for encryption (can be changed)
    const char *key = "SECRETKEY";
    int key_length = strlen(key);
    int key_table[26] = {0};
    
    // Generate key table based on the given key
    generate_key(key, key_length, key_table);
    
    // Input message
    char message[MAX_SIZE];
    printf("Enter the message to encrypt (max %d characters): ", MAX_SIZE - 1);
    fgets(message, sizeof(message), stdin);
    
    // Remove newline character if present
    message[strcspn(message, "\n")] = 0;
    
    // Encrypt the message
    char encrypted_message[MAX_SIZE] = {0};
    encrypt(message, key_table, encrypted_message, strlen(message));
    
    // Display encrypted message
    printf("Encrypted Message: ");
    display_message(encrypted_message);
    
    // Decrypt the message
    char decrypted_message[MAX_SIZE] = {0};
    decrypt(encrypted_message, key_table, decrypted_message, strlen(encrypted_message));

    // Display decrypted message
    printf("Decrypted Message: ");
    display_message(decrypted_message);
    
    return 0;
}

// Function to generate key table from the key string
void generate_key(const char *key, int key_length, int key_table[]) {
    for (int i = 0; i < 26; i++) {
        key_table[i] = i;
    }

    for (int i = 0; i < key_length; i++) {
        int index = toupper(key[i]) - 'A';
        if (index >= 0 && index < 26) {
            // Simple shift to create a key
            key_table[index] = (index + 3) % 26;  // Arbitrary shift for encryption
        }
    }
}

// Function to encrypt the message using the generated key table
void encrypt(const char *message, const int key_table[], char *encrypted_message, int message_length) {
    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            int index = toupper(message[i]) - 'A';
            encrypted_message[i] = isupper(message[i]) ? (key_table[index] + 'A') : (key_table[index] + 'a');
        } else {
            encrypted_message[i] = message[i];  // Non-alphabetic characters remain unchanged
        }
    }
    encrypted_message[message_length] = '\0';  // Null-terminate the string
}

// Function to decrypt the message using the same key table
void decrypt(const char *encrypted_message, const int key_table[], char *decrypted_message, int message_length) {
    for (int i = 0; i < message_length; i++) {
        if (isalpha(encrypted_message[i])) {
            for (int j = 0; j < 26; j++) {
                if (key_table[j] == (toupper(encrypted_message[i]) - 'A')) {
                    decrypted_message[i] = isupper(encrypted_message[i]) ? (j + 'A') : (j + 'a');
                    break;
                }
            }
        } else {
            decrypted_message[i] = encrypted_message[i];  // Non-alphabetic characters remain unchanged
        }
    }
    decrypted_message[message_length] = '\0';  // Null-terminate the string
}

// Function to display messages neatly
void display_message(const char *message) {
    printf("%s\n", message);
}