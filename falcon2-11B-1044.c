//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <openssl/aes.h>

void encrypt(const char *input, const char *key, char *output) {
    unsigned char *in;
    unsigned char *out;
    unsigned long inLen, outLen;
    AES_KEY key_struct;
    AES_set_encrypt_key(key, 256, &key_struct);

    in = (unsigned char *)input;
    inLen = strlen(input);

    out = (unsigned char *)output;
    outLen = inLen;

    AES_cbc_encrypt(in, &inLen, out, &outLen, &key_struct, AES_ENCRYPT);
}

void decrypt(const char *input, const char *key, char *output) {
    unsigned char *in;
    unsigned char *out;
    unsigned long inLen, outLen;
    AES_KEY key_struct;
    AES_set_encrypt_key(key, 256, &key_struct);

    in = (unsigned char *)input;
    inLen = strlen(input);

    out = (unsigned char *)output;
    outLen = inLen;

    AES_cbc_encrypt(in, &inLen, out, &outLen, &key_struct, AES_DECRYPT);
}

int main() {
    char input[1000], output[1000];
    char key[32];

    printf("Enter a string to encrypt: ");
    fgets(input, sizeof(input), stdin);

    printf("Enter a key for encryption and decryption: ");
    fgets(key, sizeof(key), stdin);

    encrypt(input, key, output);
    printf("Encrypted string: %s\n", output);

    printf("Enter a key for decryption: ");
    fgets(key, sizeof(key), stdin);

    decrypt(output, key, input);
    printf("Decrypted string: %s\n", input);

    return 0;
}