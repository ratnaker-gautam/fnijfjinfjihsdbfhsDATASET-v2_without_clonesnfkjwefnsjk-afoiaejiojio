//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1000
#define KEY_LENGTH 16

void generate_key(char *key);
void encrypt(char *message, char *key);
void decrypt(char *cipher, char *key);

int main() {
    char message[MAX_LENGTH];
    char key[KEY_LENGTH];
    char cipher[MAX_LENGTH];
    char decrypted[MAX_LENGTH];

    printf("Enter the message to encrypt: ");
    fgets(message, MAX_LENGTH, stdin);

    generate_key(key);

    encrypt(message, key);

    printf("Encrypted message: %s\n", cipher);

    decrypt(cipher, key);

    printf("Decrypted message: %s\n", decrypted);

    return 0;
}

void generate_key(char *key) {
    srand(time(NULL));

    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char *message, char *key) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'a' + (int)key[i % KEY_LENGTH]) % 26 + 'a';
        }
    }
}

void decrypt(char *cipher, char *key) {
    for (int i = 0; i < strlen(cipher); i++) {
        if (isalpha(cipher[i])) {
            cipher[i] = (cipher[i] - (int)key[i % KEY_LENGTH] - 'a' + 26) % 26 + 'a';
        }
    }
}