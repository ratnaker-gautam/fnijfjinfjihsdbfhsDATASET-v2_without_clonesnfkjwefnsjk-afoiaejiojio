//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int length = strlen(plaintext);
    for (int i = 0; i < length; i++) {
        int shift = (int)key[i % strlen(key)] - 97;
        ciphertext[i] = (char)(((int)plaintext[i] + shift) % 26 + 97);
    }
    ciphertext[length] = '\0';
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int length = strlen(ciphertext);
    for (int i = 0; i < length; i++) {
        int shift = 26 - (int)key[i % strlen(key)] - 97;
        plaintext[i] = (char)(((int)ciphertext[i] - shift + 26) % 26 + 97);
    }
    plaintext[length] = '\0';
}

int main() {
    char plaintext[MAX_LENGTH] = "This is a secret message";
    char key[MAX_LENGTH] = "mysecretkey";
    char ciphertext[MAX_LENGTH];

    generate_key(key, strlen(key));

    encrypt(plaintext, key, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    char decrypted_message[MAX_LENGTH];

    decrypt(ciphertext, key, decrypted_message);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}