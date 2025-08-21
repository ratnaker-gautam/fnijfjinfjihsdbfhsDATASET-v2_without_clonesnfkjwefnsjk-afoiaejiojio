//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * This function XORs two buffers together.
 */
void xor_buffers(unsigned char *buf1, unsigned char *buf2, unsigned char *out, size_t len) {
    for (size_t i = 0; i < len; i++) {
        out[i] = buf1[i] ^ buf2[i];
    }
}

/*
 * This function encrypts a buffer using the RC4 algorithm.
 */
void rc4_encrypt(unsigned char *key, size_t keylen, unsigned char *plaintext, size_t plaintextlen, unsigned char *ciphertext) {
    unsigned char s[256];
    unsigned char k[256];
    unsigned char temp;
    unsigned char i, j;

    /*
     * Initialize the S box.
     */
    for (i = 0; i < 256; i++) {
        s[i] = i;
    }

    /*
     * Initialize the key schedule.
     */
    for (i = 0; i < 256; i++) {
        k[i] = key[i % keylen];
    }

    /*
     * Key mixing.
     */
    j = 0;
    for (i = 0; i < 256; i++) {
        j = (j + s[i] + k[i]) % 256;
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
    }

    /*
     * Encryption.
     */
    i = j = 0;
    for (size_t plaintext_index = 0; plaintext_index < plaintextlen; plaintext_index++) {
        i = (i + 1) % 256;
        j = (j + s[i]) % 256;
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
        ciphertext[plaintext_index] = plaintext[plaintext_index] ^ s[(s[i] + s[j]) % 256];
    }
}

/*
 * This function decrypts a buffer using the RC4 algorithm.
 */
void rc4_decrypt(unsigned char *key, size_t keylen, unsigned char *ciphertext, size_t ciphertextlen, unsigned char *plaintext) {
    unsigned char s[256];
    unsigned char k[256];
    unsigned char temp;
    unsigned char i, j;

    /*
     * Initialize the S box.
     */
    for (i = 0; i < 256; i++) {
        s[i] = i;
    }

    /*
     * Initialize the key schedule.
     */
    for (i = 0; i < 256; i++) {
        k[i] = key[i % keylen];
    }

    /*
     * Key mixing.
     */
    j = 0;
    for (i = 0; i < 256; i++) {
        j = (j + s[i] + k[i]) % 256;
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
    }

    /*
     * Decryption.
     */
    i = j = 0;
    for (size_t ciphertext_index = 0; ciphertext_index < ciphertextlen; ciphertext_index++) {
        i = (i + 1) % 256;
        j = (j + s[i]) % 256;
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
        plaintext[ciphertext_index] = ciphertext[ciphertext_index] ^ s[(s[i] + s[j]) % 256];
    }
}

/*
 * This function prints a buffer in hexadecimal format.
 */
void print_hex(unsigned char *buf, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x", buf[i]);
    }
    printf("\n");
}

int main() {
    /*
     * The plaintext message.
     */
    const char *plaintext = "Hello, world!";

    /*
     * The key.
     */
    const char *key = "secret";

    /*
     * The ciphertext buffer.
     */
    unsigned char ciphertext[strlen(plaintext)];

    /*
     * Encrypt the plaintext.
     */
    rc4_encrypt((unsigned char *)key, strlen(key), (unsigned char *)plaintext, strlen(plaintext), ciphertext);

    /*
     * Print the ciphertext.
     */
    printf("Ciphertext: ");
    print_hex(ciphertext, strlen(plaintext));

    /*
     * Decrypt the ciphertext.
     */
    unsigned char decryptedtext[strlen(plaintext)];
    rc4_decrypt((unsigned char *)key, strlen(key), ciphertext, strlen(plaintext), decryptedtext);

    /*
     * Print the decrypted text.
     */
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}