//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *plaintext;
    char *key;
} Ciphertext;

Ciphertext *encrypt(char *plaintext, char *key) {
    Ciphertext *ciphertext = malloc(sizeof(Ciphertext));
    ciphertext->plaintext = malloc(strlen(plaintext) + 1);
    ciphertext->key = malloc(strlen(key) + 1);

    strcpy(ciphertext->plaintext, plaintext);
    strcpy(ciphertext->key, key);

    for (int i = 0; i < strlen(plaintext); i++) {
        ciphertext->plaintext[i] ^= ciphertext->key[i % strlen(key)];
    }

    return ciphertext;
}

char *decrypt(Ciphertext *ciphertext) {
    char *plaintext = malloc(strlen(ciphertext->plaintext) + 1);

    for (int i = 0; i < strlen(ciphertext->plaintext); i++) {
        plaintext[i] = ciphertext->plaintext[i] ^ ciphertext->key[i % strlen(ciphertext->key)];
    }

    return plaintext;
}

int main() {
    char *plaintext = "This is a secret message.";
    char *key = "12345";

    Ciphertext *ciphertext = encrypt(plaintext, key);

    printf("Encrypted text: %s\n", ciphertext->plaintext);

    char *decryptedtext = decrypt(ciphertext);

    printf("Decrypted text: %s\n", decryptedtext);

    free(ciphertext->plaintext);
    free(ciphertext->key);
    free(ciphertext);
    free(decryptedtext);

    return 0;
}