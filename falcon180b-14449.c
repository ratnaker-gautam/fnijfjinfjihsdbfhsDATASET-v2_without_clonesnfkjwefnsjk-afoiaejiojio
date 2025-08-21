//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 32
#define MAX_MESSAGE_LEN 256

void generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_LEN; i++) {
        char c = rand() % 26 + 'A';
        key[i] = c;
    }
    key[MAX_KEY_LEN - 1] = '\0';
}

void encrypt(char *message, char *key) {
    int i;
    for (i = 0; i < strlen(message); i++) {
        char c = message[i];
        if (isalpha(c)) {
            char k = key[i % MAX_KEY_LEN];
            int j;
            for (j = 0; j < 26; j++) {
                if (k == (char) (j + 'A')) {
                    message[i] = (char) ((c - 'A' + j) % 26 + 'A');
                    break;
                }
            }
        }
    }
}

void decrypt(char *encrypted_message, char *key) {
    int i;
    for (i = 0; i < strlen(encrypted_message); i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            char k = key[i % MAX_KEY_LEN];
            int j;
            for (j = 0; j < 26; j++) {
                if (k == (char) (j + 'A')) {
                    encrypted_message[i] = (char) ((c - 'A' - j + 26) % 26 + 'A');
                    break;
                }
            }
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LEN];
    char key[MAX_KEY_LEN];
    char encrypted_message[MAX_MESSAGE_LEN];
    char decrypted_message[MAX_MESSAGE_LEN];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LEN, stdin);

    generate_key(key);

    printf("Encrypted message: ");
    encrypt(message, key);
    printf("%s\n", encrypted_message);

    printf("Enter encrypted message to decrypt: ");
    fgets(encrypted_message, MAX_MESSAGE_LEN, stdin);

    decrypt(encrypted_message, key);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}