//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_SIZE 256
#define AES_BLOCK_SIZE 16
#define IV_SIZE AES_BLOCK_SIZE

void print_data(const char *label, const unsigned char *data, int len) {
    printf("%s: ", label);
    for (int i = 0; i < len; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

void handleErrors() {
    fprintf(stderr, "An error occurred\n");
    exit(1);
}

void aes_encrypt(const unsigned char *in, unsigned char *out, const unsigned char *key, unsigned char *iv) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, AES_KEY_SIZE, &encryptKey) < 0) {
        handleErrors();
    }
    AES_cbc_encrypt(in, out, AES_BLOCK_SIZE, &encryptKey, iv, AES_ENCRYPT);
}

void aes_decrypt(const unsigned char *in, unsigned char *out, const unsigned char *key, unsigned char *iv) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, AES_KEY_SIZE, &decryptKey) < 0) {
        handleErrors();
    }
    AES_cbc_encrypt(in, out, AES_BLOCK_SIZE, &decryptKey, iv, AES_DECRYPT);
}

int main() {
    unsigned char key[AES_KEY_SIZE/8];
    unsigned char iv[IV_SIZE];

    // Generate a random key and IV
    if (!RAND_bytes(key, sizeof(key)) || !RAND_bytes(iv, sizeof(iv))) {
        handleErrors();
    }

    print_data("Key", key, sizeof(key));
    print_data("IV", iv, sizeof(iv));

    // Input data
    const unsigned char *plaintext = (unsigned char *)"Hello, World123!"; // Note: must be multiple of 16 bytes!
    unsigned char ciphertext[AES_BLOCK_SIZE];
    unsigned char decryptedtext[AES_BLOCK_SIZE];

    printf("Plaintext: %s\n", plaintext);

    // Encrypt the plaintext
    aes_encrypt(plaintext, ciphertext, key, iv);
    print_data("Ciphertext", ciphertext, sizeof(ciphertext));

    // Reset IV for decryption
    memcpy(iv, iv, sizeof(iv));

    // Decrypt the ciphertext
    aes_decrypt(ciphertext, decryptedtext, key, iv);
    decryptedtext[AES_BLOCK_SIZE - 1] = '\0';  // Assure null-termination

    printf("Decrypted: %s\n", decryptedtext);

    return 0;
}