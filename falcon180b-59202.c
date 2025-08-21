//Falcon-180B DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000
#define MAX_CIPHER_LENGTH (MAX_MESSAGE_LENGTH + 1)

void generate_key(char *key, int length) {
    int i;
    for (i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(char *message, char *key, char *cipher) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            cipher[j++] = 'a' + (int) (message[i] - 'a' + (int) (key[i % strlen(key)] - 'a')) % 26;
        } else {
            cipher[j++] = message[i];
        }
    }
    cipher[j] = '\0';
}

void decrypt(char *cipher, char *key, char *message) {
    int i, j;
    for (i = 0, j = 0; i < strlen(cipher); i++) {
        if (isalpha(cipher[i])) {
            message[j++] = 'a' + (int) (cipher[i] - 'a' - (int) (key[i % strlen(key)] - 'a' + 26) % 26);
        } else {
            message[j++] = cipher[i];
        }
    }
    message[j] = '\0';
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char cipher[MAX_CIPHER_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    generate_key(key, rand() % MAX_KEY_LENGTH + 1);

    encrypt(message, key, cipher);

    printf("Encrypted message: %s\n", cipher);

    decrypt(cipher, key, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}