//Falcon-180B DATASET v1.0 Category: Encryption ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1000

void encrypt(char *message, char *key);
void decrypt(char *ciphertext, char *key);

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    printf("Enter a key for encryption: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    encrypt(message, key);

    printf("Encrypted message: %s\n", message);

    decrypt(message, key);

    printf("Decrypted message: %s\n", message);

    return 0;
}

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int i, j;

    for (i = 0, j = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
            message[i] = message[i] + (key[j] - 'A');
            if (message[i] > 'Z') {
                message[i] = message[i] - 26;
            }
            j++;
            if (j == key_length) {
                j = 0;
            }
        }
    }
}

void decrypt(char *ciphertext, char *key) {
    int ciphertext_length = strlen(ciphertext);
    int key_length = strlen(key);
    int i, j;

    for (i = 0, j = 0; i < ciphertext_length; i++) {
        if (isalpha(ciphertext[i])) {
            ciphertext[i] = toupper(ciphertext[i]);
            ciphertext[i] = ciphertext[i] - (key[j] - 'A');
            if (ciphertext[i] < 'A') {
                ciphertext[i] = ciphertext[i] + 26;
            }
            j++;
            if (j == key_length) {
                j = 0;
            }
        }
    }
}