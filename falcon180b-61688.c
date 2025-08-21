//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int plaintext_length = strlen(plaintext);
    int key_index = 0;
    for (int i = 0; i < plaintext_length; i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[i] = plaintext[i] ^ key[key_index];
            key_index = (key_index + 1) % KEY_LENGTH;
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int ciphertext_length = strlen(ciphertext);
    int key_index = 0;
    for (int i = 0; i < ciphertext_length; i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[i] = ciphertext[i] ^ key[key_index];
            key_index = (key_index + 1) % KEY_LENGTH;
        } else {
            plaintext[i] = ciphertext[i];
        }
    }
}

int main() {
    char plaintext[100] = "This is a secret message!";
    char key[KEY_LENGTH] = {0};
    generate_key(key);
    char ciphertext[100] = {0};
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    char decrypted_text[100] = {0};
    decrypt(ciphertext, key, decrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);
    return 0;
}