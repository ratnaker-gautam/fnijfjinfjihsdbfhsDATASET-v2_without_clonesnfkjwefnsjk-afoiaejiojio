//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char* key, unsigned char* plaintext, unsigned char* ciphertext) {
    int j = 0;
    for (int i = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            plaintext[i] = toupper(plaintext[i]);
            ciphertext[i] = plaintext[i] ^ key[j];
            j = (j + 1) % KEY_SIZE;
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
}

void decrypt(unsigned char* key, unsigned char* ciphertext, unsigned char* plaintext) {
    int j = 0;
    for (int i = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            ciphertext[i] = toupper(ciphertext[i]);
            plaintext[i] = ciphertext[i] ^ key[j];
            j = (j + 1) % KEY_SIZE;
        } else {
            plaintext[i] = ciphertext[i];
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[100] = "The quick brown fox jumps over the lazy dog. ";
    unsigned char ciphertext[100];
    encrypt(key, plaintext, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    unsigned char decrypted_text[100];
    decrypt(key, ciphertext, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}