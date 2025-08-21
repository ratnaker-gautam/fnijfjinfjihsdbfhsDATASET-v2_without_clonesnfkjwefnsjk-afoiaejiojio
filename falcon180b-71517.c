//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_PLAINTEXT_LENGTH 1000
#define MAX_CIPHERTEXT_LENGTH (MAX_PLAINTEXT_LENGTH + 1)

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int shift;
} CaesarCipher;

void generate_key(CaesarCipher *cipher) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        cipher->key[i] = rand() % 26 + 'a';
    }
    cipher->key_length = rand() % MAX_KEY_LENGTH + 1;
    cipher->shift = rand() % 26;
}

void encrypt(CaesarCipher *cipher, char *plaintext, char *ciphertext) {
    int plaintext_length = strlen(plaintext);
    int ciphertext_length = plaintext_length + 1;
    ciphertext[ciphertext_length - 1] = '\0';

    for (int i = 0; i < plaintext_length; i++) {
        if (isalpha(plaintext[i])) {
            int shift = (cipher->key[i % cipher->key_length] - 'a' + cipher->shift) % 26;
            ciphertext[i] = (isupper(plaintext[i]))? plaintext[i] + shift : plaintext[i] - shift;
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
}

void decrypt(CaesarCipher *cipher, char *ciphertext, char *plaintext) {
    int ciphertext_length = strlen(ciphertext);
    int plaintext_length = ciphertext_length - 1;

    for (int i = 0; i < ciphertext_length; i++) {
        if (isalpha(ciphertext[i])) {
            int shift = (cipher->key[i % cipher->key_length] - 'a' + 26 - cipher->shift) % 26;
            plaintext[i] = (isupper(ciphertext[i]))? ciphertext[i] - shift : ciphertext[i] + shift;
        } else {
            plaintext[i] = ciphertext[i];
        }
    }
    plaintext[plaintext_length] = '\0';
}

int main() {
    CaesarCipher cipher;
    generate_key(&cipher);

    char plaintext[MAX_PLAINTEXT_LENGTH];
    printf("Enter plaintext: ");
    fgets(plaintext, MAX_PLAINTEXT_LENGTH, stdin);

    char ciphertext[MAX_CIPHERTEXT_LENGTH];
    encrypt(&cipher, plaintext, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[MAX_PLAINTEXT_LENGTH];
    decrypt(&cipher, ciphertext, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}