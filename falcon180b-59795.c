//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 4096

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int shift;
} CaesarCipher;

void generate_key(char* key, int length) {
    for(int i=0; i<length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(char* message, int message_length, CaesarCipher cipher) {
    for(int i=0; i<message_length; i++) {
        if(isalpha(message[i])) {
            if(isupper(message[i])) {
                message[i] = (message[i] - 'A' + cipher.shift) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' + cipher.shift) % 26 + 'a';
            }
        }
    }
}

void decrypt(char* message, int message_length, CaesarCipher cipher) {
    for(int i=0; i<message_length; i++) {
        if(isalpha(message[i])) {
            if(isupper(message[i])) {
                message[i] = (message[i] - 'A' - cipher.shift + 26) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' - cipher.shift + 26) % 26 + 'a';
            }
        }
    }
}

int main() {
    CaesarCipher cipher;
    generate_key(cipher.key, MAX_KEY_LENGTH);
    cipher.key_length = strlen(cipher.key);
    cipher.shift = rand() % 26;

    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    int message_length = strlen(message);

    encrypt(message, message_length, cipher);
    printf("Encrypted message: %s\n", message);

    decrypt(message, message_length, cipher);
    printf("Decrypted message: %s\n", message);

    return 0;
}