//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_BLOCK_SIZE 16

void handleErrors(void) {
    ERR_print_errors_fp(stderr);
    abort();
}

void aes_encrypt(const unsigned char *input, unsigned char *output, const unsigned char *key, const unsigned char *iv) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, 128, &encryptKey) < 0)
        handleErrors();
    
    AES_cbc_encrypt(input, output, strlen((const char *)input) + 1, &encryptKey, (unsigned char *)iv, AES_ENCRYPT);
}

void aes_decrypt(const unsigned char *input, unsigned char *output, const unsigned char *key, const unsigned char *iv) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, 128, &decryptKey) < 0)
        handleErrors();

    AES_cbc_encrypt(input, output, AES_BLOCK_SIZE * ((strlen((const char *)input) / AES_BLOCK_SIZE) + 1), &decryptKey, (unsigned char *)iv, AES_DECRYPT);
}

int main() {
    unsigned char key[16];  // AES 128
    unsigned char iv[AES_BLOCK_SIZE];  // Initialization vector
    unsigned char input[128];
    unsigned char encrypted[128];
    unsigned char decrypted[128];

    // Generate random key and IV
    if (!RAND_bytes(key, sizeof(key)) || !RAND_bytes(iv, sizeof(iv))) {
        fprintf(stderr, "Error generating random bytes.\n");
        return 1;
    }

    printf("Enter a string to encrypt (max 128 characters): ");
    fgets((char *)input, sizeof(input), stdin);
    input[strcspn((char *)input, "\n")] = '\0'; // Remove newline character

    // Ensure input is padded to a multiple of AES_BLOCK_SIZE
    int padded_length = ((strlen((char *)input) / AES_BLOCK_SIZE) + 1) * AES_BLOCK_SIZE;
    unsigned char padded_input[padded_length];
    memset(padded_input, 0, padded_length);
    memcpy(padded_input, input, strlen((char *)input));

    // Encrypt the input
    aes_encrypt(padded_input, encrypted, key, iv);
    printf("Encrypted text: ");
    for (int i = 0; i < padded_length; i++) {
        printf("%02x", encrypted[i]);
    }
    printf("\n");

    // Decrypt the encrypted text
    aes_decrypt(encrypted, decrypted, key, iv);
    printf("Decrypted text: %s\n", decrypted);

    return 0;
}