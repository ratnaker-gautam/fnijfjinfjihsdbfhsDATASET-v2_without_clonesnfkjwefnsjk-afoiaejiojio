//Falcon-180B DATASET v1.0 Category: Encryption ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16 // length of the encryption key
#define BLOCK_SIZE 8 // size of each block of plaintext to be encrypted

void generate_key(char* key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A'; // generate a random uppercase letter
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int j = 0;
    for (int i = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[i] = plaintext[i] ^ key[j]; // XOR encryption
            j = (j + 1) % KEY_LENGTH; // move to the next key character
        } else {
            ciphertext[i] = plaintext[i]; // copy non-alphabetic characters as is
        }
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int j = 0;
    for (int i = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[i] = ciphertext[i] ^ key[j]; // XOR decryption
            j = (j + 1) % KEY_LENGTH; // move to the next key character
        } else {
            plaintext[i] = ciphertext[i]; // copy non-alphabetic characters as is
        }
    }
}

int main() {
    char plaintext[1024], ciphertext[1024], key[KEY_LENGTH];
    printf("Enter a message to encrypt:\n");
    fgets(plaintext, sizeof(plaintext), stdin);
    generate_key(key);
    encrypt(plaintext, key, ciphertext);
    printf("Encrypted message: %s\n", ciphertext);
    printf("Enter the encryption key:\n");
    fgets(key, sizeof(key), stdin);
    decrypt(ciphertext, key, plaintext);
    printf("Decrypted message: %s\n", plaintext);
    return 0;
}