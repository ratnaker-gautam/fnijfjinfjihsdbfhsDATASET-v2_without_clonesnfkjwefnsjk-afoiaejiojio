//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 100

void generate_key(char *key) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_LENGTH] = '\0';
}

void encrypt(char *message, char *key, char *ciphertext) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            ciphertext[i] = (message[i] - 'a' + key[i % MAX_KEY_LENGTH] - 'a') % 26 + 'a';
        } else {
            ciphertext[i] = message[i];
        }
    }
    ciphertext[strlen(message)] = '\0';
}

void decrypt(char *ciphertext, char *key, char *message) {
    for (int i = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            message[i] = (ciphertext[i] - key[i % MAX_KEY_LENGTH] - 'a' + 26) % 26 + 'a';
        } else {
            message[i] = ciphertext[i];
        }
    }
    message[strlen(ciphertext)] = '\0';
}

int main() {
    char key[MAX_KEY_LENGTH + 1];
    char message[MAX_MESSAGE_LENGTH + 1];
    char ciphertext[MAX_MESSAGE_LENGTH + 1];
    char decrypted_message[MAX_MESSAGE_LENGTH + 1];

    srand(time(NULL));
    generate_key(key);

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    encrypt(message, key, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    decrypt(ciphertext, key, decrypted_message);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}