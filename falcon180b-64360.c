//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 64
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
} Cipher;

void generate_key(Cipher *cipher) {
    char *key_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>/?";
    int key_length = strlen(key_chars);
    int i;

    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        cipher->key[i] = key_chars[rand() % key_length];
    }

    cipher->key[MAX_KEY_LENGTH - 1] = '\0';
}

void encrypt(Cipher *cipher) {
    int i, j;

    for (i = 0, j = 0; i < strlen(cipher->message); i++) {
        if (isalpha(cipher->message[i])) {
            cipher->encrypted_message[j++] = cipher->key[(int)cipher->message[i] - 65];
        } else {
            cipher->encrypted_message[j++] = cipher->message[i];
        }
    }

    cipher->encrypted_message[j] = '\0';
}

void decrypt(Cipher *cipher) {
    int i, j;

    for (i = 0, j = 0; i < strlen(cipher->encrypted_message); i++) {
        if (isalpha(cipher->encrypted_message[i])) {
            cipher->message[j++] = cipher->key[(int)cipher->encrypted_message[i] - 65];
        } else {
            cipher->message[j++] = cipher->encrypted_message[i];
        }
    }

    cipher->message[j] = '\0';
}

int main() {
    Cipher cipher;
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    generate_key(&cipher);
    strcpy(cipher.message, message);
    encrypt(&cipher);

    printf("Encrypted message: %s\n", cipher.encrypted_message);

    decrypt(&cipher);
    printf("Decrypted message: %s\n", cipher.message);

    return 0;
}