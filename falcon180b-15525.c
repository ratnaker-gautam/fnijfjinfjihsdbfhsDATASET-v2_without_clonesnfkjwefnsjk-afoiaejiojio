//Falcon-180B DATASET v1.0 Category: Encryption ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_PLAINTEXT_LENGTH 1000
#define MAX_CIPHERTEXT_LENGTH 2000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int shift;
} CaesarCipher;

void initialize_caesar_cipher(CaesarCipher* cipher, char* key) {
    int i;
    for (i = 0; i < strlen(key); i++) {
        cipher->key[i] = tolower(key[i]);
    }
    cipher->key_length = strlen(key);
    cipher->shift = 0;
}

char encrypt_char(char plaintext, CaesarCipher* cipher) {
    if (isalpha(plaintext)) {
        return (char) (((int) plaintext - 97 + cipher->shift) % 26 + 97);
    } else {
        return plaintext;
    }
}

void encrypt_string(char* plaintext, CaesarCipher* cipher, char* ciphertext) {
    int i;
    for (i = 0; i < strlen(plaintext); i++) {
        ciphertext[i] = encrypt_char(plaintext[i], cipher);
    }
    ciphertext[i] = '\0';
}

int main() {
    char plaintext[MAX_PLAINTEXT_LENGTH];
    char ciphertext[MAX_CIPHERTEXT_LENGTH];
    CaesarCipher cipher;

    printf("Enter the plaintext to be encrypted: ");
    fgets(plaintext, MAX_PLAINTEXT_LENGTH, stdin);

    printf("Enter the key for encryption: ");
    fgets(cipher.key, MAX_KEY_LENGTH, stdin);

    initialize_caesar_cipher(&cipher, cipher.key);

    encrypt_string(plaintext, &cipher, ciphertext);

    printf("Encrypted Ciphertext: %s\n", ciphertext);

    return 0;
}