//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_SIZE 4096

// Key generation function
void generate_key(char *public_key, char *private_key) {
    int i;
    for(i=0; i<MAX_KEY_SIZE; i++) {
        public_key[i] = rand() % 26 + 'A';
        private_key[i] = rand() % 26 + 'A';
    }
    public_key[MAX_KEY_SIZE] = '\0';
    private_key[MAX_KEY_SIZE] = '\0';
}

// Encryption function
void encrypt(char *message, char *public_key, char *ciphertext) {
    int i;
    for(i=0; i<strlen(message); i++) {
        if(isalpha(message[i])) {
            ciphertext[i] = public_key[(int) message[i] - 65];
        } else {
            ciphertext[i] = message[i];
        }
    }
    ciphertext[strlen(message)] = '\0';
}

// Decryption function
void decrypt(char *ciphertext, char *private_key, char *message) {
    int i;
    for(i=0; i<strlen(ciphertext); i++) {
        if(isalpha(ciphertext[i])) {
            message[i] = private_key[(int) ciphertext[i] - 65];
        } else {
            message[i] = ciphertext[i];
        }
    }
    message[strlen(ciphertext)] = '\0';
}

// Main function
int main() {
    char public_key[MAX_KEY_SIZE];
    char private_key[MAX_KEY_SIZE];
    char message[MAX_KEY_SIZE];
    char ciphertext[MAX_KEY_SIZE];

    // Generate keys
    generate_key(public_key, private_key);

    // Get message from user
    printf("Enter message to encrypt: ");
    scanf("%s", message);

    // Encrypt message
    encrypt(message, public_key, ciphertext);

    // Print encrypted message
    printf("Encrypted message: %s\n", ciphertext);

    // Decrypt message
    decrypt(ciphertext, private_key, message);

    // Print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}