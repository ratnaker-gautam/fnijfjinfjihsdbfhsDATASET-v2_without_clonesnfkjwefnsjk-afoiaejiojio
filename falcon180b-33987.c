//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void encrypt(char* message, char* key);
void decrypt(char* ciphertext, char* key);

int main() {
    char message[1000];
    char key[KEY_SIZE];

    printf("Enter message to encrypt: ");
    fgets(message, sizeof(message), stdin);

    printf("Enter encryption key: ");
    fgets(key, KEY_SIZE, stdin);

    encrypt(message, key);

    printf("Encrypted message: %s\n", message);

    printf("Enter decryption key: ");
    fgets(key, KEY_SIZE, stdin);

    decrypt(message, key);

    printf("Decrypted message: %s\n", message);

    return 0;
}

void encrypt(char* message, char* key) {
    int i, j, n;
    char ciphertext[1000];
    int position = 0;

    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = tolower(message[i]);
            }
            ciphertext[position] = message[i] ^ key[i % KEY_SIZE];
            position++;
        } else {
            ciphertext[position] = message[i];
            position++;
        }
    }
    ciphertext[position] = '\0';
    strcpy(message, ciphertext);
}

void decrypt(char* ciphertext, char* key) {
    int i, j, n;
    char message[1000];
    int position = 0;

    for (i = 0; ciphertext[i]!= '\0'; i++) {
        if (isalpha(ciphertext[i])) {
            if (isupper(ciphertext[i])) {
                ciphertext[i] = tolower(ciphertext[i]);
            }
            message[position] = ciphertext[i] ^ key[i % KEY_SIZE];
            position++;
        } else {
            message[position] = ciphertext[i];
            position++;
        }
    }
    message[position] = '\0';
    strcpy(ciphertext, message);
}