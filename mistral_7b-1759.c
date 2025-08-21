//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define KEY_SIZE 25
#define BLOCK_SIZE 10

typedef struct {
    char key[KEY_SIZE];
    char iv[BLOCK_SIZE];
} ShiftEncKey;

ShiftEncKey generateKey(void) {
    ShiftEncKey key;
    bool generated = false;
    int i;

    while (!generated) {
        memset(key.key, rand() % 256, KEY_SIZE);
        memset(key.iv, rand() % 256, BLOCK_SIZE);
        generated = true;

        for (i = 0; i < KEY_SIZE && key.key[i] != 0; i++);

        if (i < KEY_SIZE) {
            generated = false;
        }
    }

    return key;
}

void encrypt(const ShiftEncKey *key, const char *plaintext, char *ciphertext) {
    int i, j, shift;

    for (i = 0, j = 0; plaintext[i] != '\0'; i++) {
        shift = key->key[i % KEY_SIZE];
        ciphertext[j++] = plaintext[i] ^ shift;
    }

    ciphertext[j] = '\0';
}

void decrypt(const ShiftEncKey *key, const char *ciphertext, char *plaintext) {
    int i, j, shift;

    for (i = 0, j = 0; ciphertext[i] != '\0'; i++) {
        shift = key->key[i % KEY_SIZE];
        plaintext[j++] = ciphertext[i] ^ shift;
    }

    plaintext[j] = '\0';
}

void printKey(const ShiftEncKey *key) {
    printf("Key: ");
    puts(key->key);
    printf("IV : ");
    puts(key->iv);
}

int main() {
    ShiftEncKey key = generateKey();
    char plaintext[100] = "This is a secret message!";
    char ciphertext[100];
    char decrypted[100];

    encrypt(&key, plaintext, ciphertext);
    printf("Encrypted message: %s\n", ciphertext);

    decrypt(&key, ciphertext, decrypted);
    printf("Decrypted message: %s\n", decrypted);

    printKey(&key);

    return 0;
}