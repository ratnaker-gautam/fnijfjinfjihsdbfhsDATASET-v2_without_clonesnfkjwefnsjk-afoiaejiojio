//Falcon-180B DATASET v1.0 Category: Encryption ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 100

void encrypt(char *message) {
    int i, j, key = 5;
    for (i = 0, j = 0; message[i]; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' + key) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' + key) % 26 + 'a';
            }
        } else {
            message[j++] = message[i];
        }
    }
    message[j] = '\0';
}

void decrypt(char *message) {
    int i, j, key = 5;
    for (i = 0, j = 0; message[i]; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' - key + 26) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' - key + 26) % 26 + 'a';
            }
        } else {
            message[j++] = message[i];
        }
    }
    message[j] = '\0';
}

int main() {
    char message[BUFFER_SIZE];
    printf("Enter a message to encrypt: ");
    fgets(message, BUFFER_SIZE, stdin);
    encrypt(message);
    printf("Encrypted message: %s\n", message);

    printf("Enter the encrypted message to decrypt: ");
    fgets(message, BUFFER_SIZE, stdin);
    decrypt(message);
    printf("Decrypted message: %s\n", message);

    return 0;
}