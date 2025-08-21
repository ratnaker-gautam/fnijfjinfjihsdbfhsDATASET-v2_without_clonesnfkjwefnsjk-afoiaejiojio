//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 1000

void encrypt(char *message, char *key) {
    int i, j;
    char cipher[SIZE];
    memset(cipher, 0, SIZE);
    int key_length = strlen(key);
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 65 + key_length) % 26 + 65;
            } else {
                message[i] = (message[i] - 97 + key_length) % 26 + 97;
            }
        } else {
            message[i] = message[i];
        }
        strcat(cipher, &message[i]);
    }
    printf("Encrypted message: %s\n", cipher);
}

void decrypt(char *cipher, char *key) {
    int i, j;
    char message[SIZE];
    memset(message, 0, SIZE);
    int key_length = strlen(key);
    for (i = 0; i < strlen(cipher); i++) {
        if (isalpha(cipher[i])) {
            if (isupper(cipher[i])) {
                cipher[i] = (cipher[i] - 65 - key_length + 26) % 26 + 65;
            } else {
                cipher[i] = (cipher[i] - 97 - key_length + 26) % 26 + 97;
            }
        } else {
            cipher[i] = cipher[i];
        }
        strcat(message, &cipher[i]);
    }
    printf("Decrypted message: %s\n", message);
}

int main() {
    char message[SIZE];
    char key[SIZE];
    printf("Enter message to encrypt: ");
    fgets(message, SIZE, stdin);
    printf("Enter key: ");
    fgets(key, SIZE, stdin);
    encrypt(message, key);
    decrypt(message, key);
    return 0;
}