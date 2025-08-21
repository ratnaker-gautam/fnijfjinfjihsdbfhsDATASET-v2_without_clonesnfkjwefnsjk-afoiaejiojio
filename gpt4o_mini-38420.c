//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: satisfied
#include <stdio.h>
#include <openssl/aes.h>
#include <string.h>
#include <stdlib.h>

void handleErrors() {
    printf("Error occurred!\n");
    exit(EXIT_FAILURE);
}

void AES_Encrypt(const unsigned char *in, unsigned char *out, const unsigned char *key) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, 128, &encryptKey) < 0) {
        handleErrors();
    }
    AES_encrypt(in, out, &encryptKey);
}

void AES_Decrypt(const unsigned char *in, unsigned char *out, const unsigned char *key) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, 128, &decryptKey) < 0) {
        handleErrors();
    }
    AES_decrypt(in, out, &decryptKey);
}

void printHex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    const unsigned char key[16] = "mysecurekey1234"; // 128-bit key
    unsigned char data[16] = "Hello, World!"; // Must be 16 bytes for AES-128
    unsigned char encrypted[16];
    unsigned char decrypted[16];

    printf("Original Data: %s\n", data);
    
    // Encrypt the data
    AES_Encrypt(data, encrypted, key);
    printf("Encrypted Data (Hex): ");
    printHex(encrypted, sizeof(encrypted));

    // Decrypt the data
    AES_Decrypt(encrypted, decrypted, key);
    decrypted[15] = '\0'; // Null-terminate for string output

    printf("Decrypted Data: %s\n", decrypted);

    return 0;
}