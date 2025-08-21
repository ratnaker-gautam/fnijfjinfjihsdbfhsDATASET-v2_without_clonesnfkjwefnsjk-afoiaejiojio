//Falcon-180B DATASET v1.0 Category: Encryption ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} EncryptionKey;

void generate_key(EncryptionKey *key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    char *p;
    int i;

    srand(time(NULL));
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        p = charset + rand() % strlen(charset);
        key->key[i] = *p;
    }
    key->key_length = rand() % MAX_KEY_LENGTH;
}

void encrypt_message(EncryptionKey *key, char *message) {
    int i, j;
    char *p;

    for (i = 0, p = message; *p; p++) {
        if (isalpha(*p)) {
            if (isupper(*p)) {
                *p = 'A' + ((*p - 'A') + key->key_length) % 26;
            } else {
                *p = 'a' + ((*p - 'a') + key->key_length) % 26;
            }
        }
    }
}

void decrypt_message(EncryptionKey *key, char *message) {
    int i, j;
    char *p;

    for (i = 0, p = message; *p; p++) {
        if (isalpha(*p)) {
            if (isupper(*p)) {
                *p = 'A' + ((*p - 'A' - key->key_length + 26) % 26);
            } else {
                *p = 'a' + ((*p - 'a' - key->key_length + 26) % 26);
            }
        }
    }
}

int main() {
    EncryptionKey key;
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    generate_key(&key);
    encrypt_message(&key, message);

    printf("Encrypted message: %s\n", message);

    decrypt_message(&key, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}