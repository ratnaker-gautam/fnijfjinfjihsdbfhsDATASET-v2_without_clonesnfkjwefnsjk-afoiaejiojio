//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_LENGTH 8

void generate_key(char* key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        char c = rand() % 62 + 'a';
        if (isupper(c)) {
            c = tolower(c);
        }
        key[i] = c;
    }
}

void encrypt(char* message, char* key, char* ciphertext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            ciphertext[j] = toupper(message[i] ^ key[i % KEY_LENGTH]);
            j++;
        }
    }
    ciphertext[j] = '\0';
}

void decrypt(char* ciphertext, char* key, char* message) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            message[j] = toupper(ciphertext[i] ^ key[i % KEY_LENGTH]);
            j++;
        }
    }
    message[j] = '\0';
}

int main() {
    char message[1000];
    char key[KEY_LENGTH];
    char ciphertext[1000];

    // Get message from user
    printf("Enter message to encrypt: ");
    fgets(message, 1000, stdin);
    message[strcspn(message, "\n")] = '\0';

    // Generate encryption key
    generate_key(key);

    // Encrypt message
    encrypt(message, key, ciphertext);

    // Print encrypted message
    printf("Encrypted message: %s\n", ciphertext);

    // Get ciphertext from user
    printf("Enter ciphertext to decrypt: ");
    fgets(ciphertext, 1000, stdin);
    ciphertext[strcspn(ciphertext, "\n")] = '\0';

    // Decrypt ciphertext
    decrypt(ciphertext, key, message);

    // Print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}