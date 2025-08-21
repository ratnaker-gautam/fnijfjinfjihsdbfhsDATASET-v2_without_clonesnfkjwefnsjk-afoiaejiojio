//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 32 // 256 bits
#define ENCRYPT 1
#define DECRYPT 0

void handleErrors(void) {
    fprintf(stderr, "An error occurred.\n");
    exit(EXIT_FAILURE);
}

void aes_encrypt(const unsigned char *key, const unsigned char *in_data, unsigned char *out_data) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, KEY_SIZE * 8, &encryptKey) != 0) {
        handleErrors();
    }

    AES_ecb_encrypt(in_data, out_data, &encryptKey, ENCRYPT);
}

void aes_decrypt(const unsigned char *key, const unsigned char *in_data, unsigned char *out_data) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, KEY_SIZE * 8, &decryptKey) != 0) {
        handleErrors();
    }

    AES_ecb_encrypt(in_data, out_data, &decryptKey, DECRYPT);
}

void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, KEY_SIZE)) {
        handleErrors();
    }
}

void print_hex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main(void) {
    unsigned char key[KEY_SIZE];
    unsigned char input[BLOCK_SIZE] = "Hello World!!!1";  // Must be BLOCK_SIZE (16 bytes)
    unsigned char encrypted[BLOCK_SIZE];
    unsigned char decrypted[BLOCK_SIZE];

    generate_key(key);

    printf("Key: ");
    print_hex(key, KEY_SIZE);

    aes_encrypt(key, input, encrypted);
    printf("Encrypted: ");
    print_hex(encrypted, BLOCK_SIZE);

    aes_decrypt(key, encrypted, decrypted);
    printf("Decrypted: ");
    print_hex(decrypted, BLOCK_SIZE);

    // Print original input as HEX for comparison
    printf("Input: ");
    print_hex(input, BLOCK_SIZE);

    if (memcmp(input, decrypted, BLOCK_SIZE) == 0) {
        printf("Success: Decryption matches original input!\n");
    } else {
        printf("Error: Decryption does not match original input.\n");
    }

    return 0;
}