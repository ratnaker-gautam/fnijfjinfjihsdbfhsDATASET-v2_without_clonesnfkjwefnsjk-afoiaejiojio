//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Ephemeral_Encryption {
    char *key;
    int key_len;
};

struct Ephemeral_Encryption *ephemeral_encryption_new(char *key, int key_len) {
    struct Ephemeral_Encryption *ee = malloc(sizeof(struct Ephemeral_Encryption));
    if (!ee) {
        return NULL;
    }

    ee->key = malloc(key_len + 1);
    if (!ee->key) {
        free(ee);
        return NULL;
    }

    memcpy(ee->key, key, key_len);
    ee->key_len = key_len;

    return ee;
}

void ephemeral_encryption_free(struct Ephemeral_Encryption *ee) {
    if (!ee) {
        return;
    }

    free(ee->key);
    free(ee);
}

char *ephemeral_encryption_encrypt(struct Ephemeral_Encryption *ee, char *plaintext, int plaintext_len) {
    if (!ee || !plaintext) {
        return NULL;
    }

    char *ciphertext = malloc(plaintext_len + 1);
    if (!ciphertext) {
        return NULL;
    }

    for (int i = 0; i < plaintext_len; i++) {
        ciphertext[i] = plaintext[i] ^ ee->key[i % ee->key_len];
    }

    ciphertext[plaintext_len] = '\0';

    return ciphertext;
}

char *ephemeral_encryption_decrypt(struct Ephemeral_Encryption *ee, char *ciphertext, int ciphertext_len) {
    if (!ee || !ciphertext) {
        return NULL;
    }

    char *plaintext = malloc(ciphertext_len + 1);
    if (!plaintext) {
        return NULL;
    }

    for (int i = 0; i < ciphertext_len; i++) {
        plaintext[i] = ciphertext[i] ^ ee->key[i % ee->key_len];
    }

    plaintext[ciphertext_len] = '\0';

    return plaintext;
}

int main() {
    char *key = "This is a secret key";
    int key_len = strlen(key);

    struct Ephemeral_Encryption *ee = ephemeral_encryption_new(key, key_len);
    if (!ee) {
        fprintf(stderr, "Error: Could not create ephemeral encryption object\n");
        return EXIT_FAILURE;
    }

    char *plaintext = "This is a secret message";
    int plaintext_len = strlen(plaintext);

    char *ciphertext = ephemeral_encryption_encrypt(ee, plaintext, plaintext_len);
    if (!ciphertext) {
        fprintf(stderr, "Error: Could not encrypt plaintext\n");
        ephemeral_encryption_free(ee);
        return EXIT_FAILURE;
    }

    char *decrypted_plaintext = ephemeral_encryption_decrypt(ee, ciphertext, plaintext_len);
    if (!decrypted_plaintext) {
        fprintf(stderr, "Error: Could not decrypt ciphertext\n");
        free(ciphertext);
        ephemeral_encryption_free(ee);
        return EXIT_FAILURE;
    }

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);
    printf("Decrypted plaintext: %s\n", decrypted_plaintext);

    free(ciphertext);
    free(decrypted_plaintext);
    ephemeral_encryption_free(ee);

    return EXIT_SUCCESS;
}