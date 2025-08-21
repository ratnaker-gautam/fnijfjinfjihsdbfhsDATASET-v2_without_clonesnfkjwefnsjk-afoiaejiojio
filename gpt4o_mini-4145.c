//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void encrypt(char *plaintext, char *ciphertext, char *key);
void decrypt(char *ciphertext, char *plaintext, char *key);
void create_key(char *key);

// Main function
int main() {
    char plaintext[MAX_LENGTH];
    char ciphertext[MAX_LENGTH];
    char decryptedtext[MAX_LENGTH];
    char key[26];

    printf("Welcome to the C Encryption Adventure!\n");
    printf("Let's create your special key for encryption! \n");
    create_key(key);

    printf("\nPlease enter the message you want to encrypt: ");
    fgets(plaintext, MAX_LENGTH, stdin);
    plaintext[strcspn(plaintext, "\n")] = 0; // Remove newline character

    encrypt(plaintext, ciphertext, key);
    printf("\nYour encrypted message is: %s\n", ciphertext);

    decrypt(ciphertext, decryptedtext, key);
    printf("And here is your decrypted message: %s\n", decryptedtext);

    return 0;
}

// Function to encrypt the plaintext
void encrypt(char *plaintext, char *ciphertext, char *key) {
    int i = 0;
    while (plaintext[i] != '\0') {
        if (isalpha(plaintext[i])) {
            char base = isupper(plaintext[i]) ? 'A' : 'a';
            ciphertext[i] = key[tolower(plaintext[i]) - 'a'];
            ciphertext[i] = isupper(plaintext[i]) ? toupper(ciphertext[i]) : tolower(ciphertext[i]);
        } else {
            ciphertext[i] = plaintext[i]; // Non-alpha characters remain unchanged
        }
        i++;
    }
    ciphertext[i] = '\0'; // null-terminate the ciphertext
}

// Function to decrypt the ciphertext
void decrypt(char *ciphertext, char *plaintext, char *key) {
    int i = 0;
    while (ciphertext[i] != '\0') {
        if (isalpha(ciphertext[i])) {
            char base = isupper(ciphertext[i]) ? 'A' : 'a';
            for (int j = 0; j < 26; j++) {
                if (key[j] == tolower(ciphertext[i])) {
                    plaintext[i] = 'a' + j;
                    plaintext[i] = isupper(ciphertext[i]) ? toupper(plaintext[i]) : tolower(plaintext[i]);
                    break;
                }
            }
        } else {
            plaintext[i] = ciphertext[i]; // Non-alpha characters remain unchanged
        }
        i++;
    }
    plaintext[i] = '\0'; // null-terminate the plaintext
}

// Function to create a simple key (as a substitution cipher)
void create_key(char *key) {
    // Simple fixed substitution for this example (like a shift cipher)
    const char *raw = "abcdefghijklmnopqrstuvwxyz";
    const char *substituted = "qwertyuiopasdfghjklzxcvbnm"; // Example substitution key

    for (int i = 0; i < 26; i++) {
        key[i] = substituted[i];
    }
}