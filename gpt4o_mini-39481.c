//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE 1024
#define ALPHABET_SIZE 26

typedef struct {
    char key[ALPHABET_SIZE];
    char inverse_key[ALPHABET_SIZE];
} SubstitutionCipher;

void initialize_keys(SubstitutionCipher* cipher, const char* key) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        cipher->key[i] = key[i];
        cipher->inverse_key[key[i] - 'A'] = 'A' + i;
    }
}

void encrypt(const SubstitutionCipher* cipher, const char* plaintext, char* ciphertext) {
    for (int i = 0; plaintext[i] != '\0'; i++) {
        if (isupper(plaintext[i])) {
            ciphertext[i] = cipher->key[plaintext[i] - 'A'];
        } else if (islower(plaintext[i])) {
            ciphertext[i] = tolower(cipher->key[toupper(plaintext[i]) - 'A']);
        } else {
            ciphertext[i] = plaintext[i]; // Non-alphabetic characters remain unchanged
        }
    }
}

void decrypt(const SubstitutionCipher* cipher, const char* ciphertext, char* plaintext) {
    for (int i = 0; ciphertext[i] != '\0'; i++) {
        if (isupper(ciphertext[i])) {
            plaintext[i] = cipher->inverse_key[ciphertext[i] - 'A'];
        } else if (islower(ciphertext[i])) {
            plaintext[i] = tolower(cipher->inverse_key[toupper(ciphertext[i]) - 'A']);
        } else {
            plaintext[i] = ciphertext[i]; // Non-alphabetic characters remain unchanged
        }
    }
}

void get_user_input(char* buffer, const char* prompt) {
    printf("%s", prompt);
    fgets(buffer, BUF_SIZE, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove the newline character
}

int main() {
    SubstitutionCipher cipher;
    char key[ALPHABET_SIZE + 1];
    char plaintext[BUF_SIZE];
    char ciphertext[BUF_SIZE];
    char decrypted[BUF_SIZE];

    // Custom key setup. Change this to any valid substitution key.
    const char* default_key = "QWERTYUIOPASDFGHJKLZXCVBNM"; // Uppercase letters only
    strcpy(key, default_key);

    initialize_keys(&cipher, key);
    
    while (1) {
        printf("\n--- Substitution Cipher ---\n");
        int choice;
        
        printf("Select an option:\n");
        printf("1. Encrypt text\n");
        printf("2. Decrypt text\n");
        printf("3. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character after scanf

        switch (choice) {
            case 1:
                get_user_input(plaintext, "Enter plaintext to encrypt: ");
                encrypt(&cipher, plaintext, ciphertext);
                printf("Encrypted text: %s\n", ciphertext);
                break;
            case 2:
                get_user_input(ciphertext, "Enter ciphertext to decrypt: ");
                decrypt(&cipher, ciphertext, plaintext);
                printf("Decrypted text: %s\n", plaintext);
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}