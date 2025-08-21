//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

void generate_key(char *key) {
    int i;

    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }

    key[MAX_KEY_LENGTH-1] = '\0';
}

void encrypt(char *message, char *key) {
    int i, j;
    char encrypted_message[MAX_MESSAGE_LENGTH];

    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            encrypted_message[j++] = (message[i] + key[i % MAX_KEY_LENGTH]) % 26 + 'a';
        } else {
            encrypted_message[j++] = message[i];
        }
    }

    encrypted_message[j] = '\0';

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char *encrypted_message, char *key) {
    int i, j;
    char decrypted_message[MAX_MESSAGE_LENGTH];

    for (i = 0, j = 0; encrypted_message[i]!= '\0'; i++) {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[j++] = (encrypted_message[i] - key[i % MAX_KEY_LENGTH] + 26) % 26 + 'a';
        } else {
            decrypted_message[j++] = encrypted_message[i];
        }
    }

    decrypted_message[j] = '\0';

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    generate_key(key);

    encrypt(message, key);

    printf("Enter the encrypted message to decrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    decrypt(message, key);

    return 0;
}