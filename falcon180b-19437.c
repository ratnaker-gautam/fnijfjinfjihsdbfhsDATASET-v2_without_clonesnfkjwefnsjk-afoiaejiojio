//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int shift;
} caesar_cipher;

void generate_key(caesar_cipher *cipher) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        cipher->key[i] = rand() % 26 + 'A';
    }
    cipher->key_length = rand() % MAX_KEY_LENGTH;
    cipher->shift = rand() % 26;
}

void caesar_encrypt(caesar_cipher *cipher, char *message) {
    int i;
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' + cipher->shift) % 26 + 'A';
        }
    }
}

void caesar_decrypt(caesar_cipher *cipher, char *message) {
    int i;
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' - cipher->shift + 26) % 26 + 'A';
        }
    }
}

int main() {
    caesar_cipher cipher;
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    srand(time(NULL));
    generate_key(&cipher);

    printf("Key: %s\nShift: %d\n", cipher.key, cipher.shift);

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    caesar_encrypt(&cipher, message);
    printf("Encrypted message: %s\n", message);

    caesar_decrypt(&cipher, message);
    printf("Decrypted message: %s\n", message);

    return 0;
}