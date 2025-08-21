//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26
#define MAX_MESSAGE_LENGTH 1024

// Substitution cipher structure
typedef struct {
    char original[ALPHABET_SIZE];
    char substitute[ALPHABET_SIZE];
} SubstitutionCipher;

// Function prototypes
void initialize_cipher(SubstitutionCipher *cipher);
void encrypt_message(const char *message, const SubstitutionCipher *cipher, char *encrypted);
void decrypt_message(const char *encrypted, const SubstitutionCipher *cipher, char *decrypted);
void convert_to_uppercase(char *str);

int main() {
    SubstitutionCipher cipher;
    char message[MAX_MESSAGE_LENGTH];
    char encrypted[MAX_MESSAGE_LENGTH];
    char decrypted[MAX_MESSAGE_LENGTH];

    // Initialize the cipher
    initialize_cipher(&cipher);

    // Get user input for the message
    printf("Enter your message (max %d characters): ", MAX_MESSAGE_LENGTH - 1);
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';  // Remove newline character

    // Encrypt the message
    encrypt_message(message, &cipher, encrypted);
    printf("Encrypted Message: %s\n", encrypted);

    // Decrypt the message
    decrypt_message(encrypted, &cipher, decrypted);
    printf("Decrypted Message: %s\n", decrypted);

    return 0;
}

// Function to initialize the substitution cipher
void initialize_cipher(SubstitutionCipher *cipher) {
    const char *original = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *substitute = "QWERTYUIOPASDFGHJKLZXCVBNM"; // Example substitution

    strcpy(cipher->original, original);
    strcpy(cipher->substitute, substitute);
}

// Function to encrypt the message
void encrypt_message(const char *message, const SubstitutionCipher *cipher, char *encrypted) {
    int i, index;
    int length = strlen(message);
    
    for (i = 0; i < length; i++) {
        if (isalpha(message[i])) {
            // Convert character to uppercase
            char upper_char = toupper(message[i]);
            // Find the index in the original alphabet
            index = upper_char - 'A';
            // Substitute with the corresponding character
            encrypted[i] = cipher->substitute[index];
        } else {
            encrypted[i] = message[i];  // Non-alphabet characters remain unchanged
        }
    }
    encrypted[length] = '\0'; // Null-terminate the string
}

// Function to decrypt the encrypted message
void decrypt_message(const char *encrypted, const SubstitutionCipher *cipher, char *decrypted) {
    int i, index;
    int length = strlen(encrypted);
    
    for (i = 0; i < length; i++) {
        if (isalpha(encrypted[i])) {
            // Convert character to uppercase
            char upper_char = toupper(encrypted[i]);
            // Find the index in the substitute alphabet
            index = strchr(cipher->substitute, upper_char) - cipher->substitute;
            // Substitute back with the original character
            decrypted[i] = cipher->original[index];
        } else {
            decrypted[i] = encrypted[i];  // Non-alphabet characters remain unchanged
        }
    }
    decrypted[length] = '\0'; // Null-terminate the string
}

// Function to convert a string to uppercase (not utilized, but useful for extension)
void convert_to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}