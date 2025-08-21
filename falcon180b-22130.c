//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_MESSAGE_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
} Cipher;

Cipher create_cipher(char* key) {
    Cipher cipher;
    strcpy(cipher.key, key);
    cipher.key_size = strlen(key);
    return cipher;
}

void encrypt(Cipher cipher, char* message) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++, j++) {
        if (j == cipher.key_size) {
            j = 0;
        }
        message[i] = message[i] ^ cipher.key[j];
    }
}

void decrypt(Cipher cipher, char* message) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++, j++) {
        if (j == cipher.key_size) {
            j = 0;
        }
        message[i] = message[i] ^ cipher.key[j];
    }
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];
    Cipher cipher;

    printf("Enter message: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    printf("Enter key: ");
    fgets(key, MAX_KEY_SIZE, stdin);

    cipher = create_cipher(key);

    encrypt(cipher, message);

    printf("Encrypted message: %s\n", message);

    decrypt(cipher, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}