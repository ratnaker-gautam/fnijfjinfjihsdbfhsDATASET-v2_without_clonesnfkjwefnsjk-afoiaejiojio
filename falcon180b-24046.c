//Falcon-180B DATASET v1.0 Category: Encryption ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 16

void generate_key(char *key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char *message, char *key, char *ciphertext) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int j = 0;

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                ciphertext[i] = key[j] + 'A' - 'a';
            } else {
                ciphertext[i] = key[j] + 'a' - 'A';
            }
            j = (j + 1) % key_length;
        } else {
            ciphertext[i] = message[i];
        }
    }
}

void decrypt(char *ciphertext, char *key, char *message) {
    int ciphertext_length = strlen(ciphertext);
    int key_length = strlen(key);
    int j = 0;

    for (int i = 0; i < ciphertext_length; i++) {
        if (isalpha(ciphertext[i])) {
            if (isupper(ciphertext[i])) {
                message[i] = 'A' + (ciphertext[i] - key[j] + 26) % 26;
            } else {
                message[i] = 'a' + (ciphertext[i] - key[j] + 26) % 26;
            }
            j = (j + 1) % key_length;
        } else {
            message[i] = ciphertext[i];
        }
    }
}

int main() {
    char message[MAX_KEY_LENGTH + 1] = "Hello, World!";
    char key[MAX_KEY_LENGTH + 1] = "secretkey";
    char ciphertext[MAX_KEY_LENGTH + 1];
    char decrypted_message[MAX_KEY_LENGTH + 1];

    generate_key(key, MAX_KEY_LENGTH);

    encrypt(message, key, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    decrypt(ciphertext, key, decrypted_message);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}