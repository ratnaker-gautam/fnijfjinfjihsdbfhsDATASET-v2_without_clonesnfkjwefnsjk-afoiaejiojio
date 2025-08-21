//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random key
void generate_key(char *key, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

// Function to encrypt a message using the Caesar cipher
void caesar_encrypt(char *message, char *key, char *cipher) {
    int length = strlen(message);
    for (int i = 0; i < length; i++) {
        char c = tolower(message[i]);
        if (c >= 'a' && c <= 'z') {
            cipher[i] = (c - 'a' + (key[i % strlen(key)] - 'a') % 26) % 26 + 'a';
        } else {
            cipher[i] = c;
        }
    }
    cipher[length] = '\0';
}

// Function to decrypt a message using the Caesar cipher
void caesar_decrypt(char *cipher, char *key, char *message) {
    int length = strlen(cipher);
    for (int i = 0; i < length; i++) {
        char c = tolower(cipher[i]);
        if (c >= 'a' && c <= 'z') {
            message[i] = (c - 'a' - (key[i % strlen(key)] - 'a') % 26 + 26) % 26 + 'a';
        } else {
            message[i] = c;
        }
    }
    message[length] = '\0';
}

int main() {
    char message[100];
    char key[100];
    char cipher[100];

    // Get message from user
    printf("Enter a message to encrypt/decrypt: ");
    fgets(message, sizeof(message), stdin);

    // Generate a random key
    generate_key(key, strlen(message));

    // Encrypt message using the Caesar cipher
    caesar_encrypt(message, key, cipher);

    // Print encrypted message
    printf("Encrypted message: %s\n", cipher);

    // Decrypt message using the Caesar cipher
    caesar_decrypt(cipher, key, message);

    // Print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}