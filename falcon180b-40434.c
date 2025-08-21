//Falcon-180B DATASET v1.0 Category: Encryption ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} encryption_key;

void generate_key(encryption_key* key) {
    printf("Enter encryption key: ");
    fgets(key->key, MAX_KEY_LENGTH, stdin);
    key->key_length = strlen(key->key);
}

void encrypt(char* message, encryption_key* key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            char c = tolower(message[i]);
            c = (c - 'a' + key->key_length) % 26 + 'a';
            message[i] = c;
        } else {
            message[i] = message[i];
        }
    }
    message[i] = '\0';
}

void decrypt(char* message, encryption_key* key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            char c = tolower(message[i]);
            c = (c - 'a' - key->key_length + 26) % 26 + 'a';
            message[i] = c;
        } else {
            message[i] = message[i];
        }
    }
    message[i] = '\0';
}

int main() {
    encryption_key key;
    generate_key(&key);

    char message[MAX_MESSAGE_LENGTH];
    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    encrypt(message, &key);
    printf("Encrypted message: %s\n", message);

    decrypt(message, &key);
    printf("Decrypted message: %s\n", message);

    return 0;
}