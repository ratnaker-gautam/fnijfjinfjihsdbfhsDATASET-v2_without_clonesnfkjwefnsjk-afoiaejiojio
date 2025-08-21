//Gemma-7B DATASET v1.0 Category: Cryptography Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <openssl/crypto.h>

int main()
{
    unsigned char key[] = "This is a secret key";
    unsigned char msg[] = "Hello, world!";
    unsigned char enc_msg[1024];
    unsigned char dec_msg[1024];
    int len;

    // Encrypt the message
    len = Crypto_Encrypt(key, msg, enc_msg);

    // Print the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < len; i++)
    {
        printf("%02x ", enc_msg[i]);
    }

    printf("\n");

    // Decrypt the message
    len = Crypto_Decrypt(key, enc_msg, dec_msg);

    // Print the decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < len; i++)
    {
        printf("%c ", dec_msg[i]);
    }

    printf("\n");

    return 0;
}

int Crypto_Encrypt(unsigned char *key, unsigned char *msg, unsigned char *enc_msg)
{
    int len = strlen(msg) + 1;
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, key);
    EVP_EncryptUpdate(ctx, enc_msg, &len, msg, len);
    EVP_EncryptFinal_ex(ctx, enc_msg, &len);
    EVP_CIPHER_CTX_free(ctx);
    return len;
}

int Crypto_Decrypt(unsigned char *key, unsigned char *enc_msg, unsigned char *dec_msg)
{
    int len = strlen(enc_msg) + 1;
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, key);
    EVP_DecryptUpdate(ctx, dec_msg, &len, enc_msg, len);
    EVP_DecryptFinal_ex(ctx, dec_msg, &len);
    EVP_CIPHER_CTX_free(ctx);
    return len;
}