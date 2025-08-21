//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

int encrypt(unsigned char * plaintext, int plaintext_len, unsigned char * key,
            unsigned char * iv, unsigned char * ciphertext)
{
    EVP_CIPHER_CTX * ctx;

    int ciphertext_len;

    /* Create and initialise the context */
    if(!(ctx = EVP_CIPHER_CTX_new()))
        return -1;

    /* Initialise the encryption operation. */
    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
        return -1;

    /*
     * Provide the message to be encrypted, and obtain the encrypted output.
     * EVP_EncryptUpdate can be called multiple times if necessary
     */
    if (1 != EVP_EncryptUpdate(ctx, ciphertext, &ciphertext_len, plaintext, plaintext_len))
        return -1;

    /* Finalise the encryption. Normally ciphertext_len < plaintext_len */
    if (1 != EVP_EncryptFinal_ex(ctx, ciphertext + ciphertext_len, &ciphertext_len))
        return -1;

    /* Clean up */
    EVP_CIPHER_CTX_free(ctx);

    return ciphertext_len;
}

int decrypt(unsigned char * ciphertext, int ciphertext_len, unsigned char * key,
        unsigned char * iv, unsigned char *plaintext)
{
    EVP_CIPHER_CTX *ctx;
    int plaintext_len;

    /* Create and initialise the context */
    if(!(ctx = EVP_CIPHER_CTX_new()))
        return -1;

    /* Initialise the decryption operation. */
    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
        return -1;

    /*
     * Provide the message to be decrypted, and obtain the decrypted output.
     * EVP_DecryptUpdate can be called multiple times if necessary.
     */
    if (1 != EVP_DecryptUpdate(ctx, plaintext, &plaintext_len, ciphertext, ciphertext_len))
        return -1;

    /* Finalise the decryption. A positive return value indicates success,
     * anything else is a failure - the plaintext is not trustworthy.
     */
     if (1 != EVP_DecryptFinal_ex(ctx, plaintext + plaintext_len, &plaintext_len))
         return -1;

     /* Clean up */
     EVP_CIPHER_CTX_free(ctx);

     return plaintext_len;
}

int main(int argc, char * argv[])
{
    /* Set up the key and iv. Do I need to say to not hard code these in a production environment? :-) */
    unsigned char * key = (unsigned char *)"01234567890123456789012345678901";
    unsigned char * iv = (unsigned char *)"0123456789012345";

    /* Get the plaintext from the user */
    char plaintext[1024];
    printf("Enter the plaintext to encrypt: ");
    fgets(plaintext, 1024, stdin);

    /* Encrypt the plaintext */
    unsigned char ciphertext[1024];
    int ciphertext_len = encrypt(plaintext, strlen(plaintext), key, iv, ciphertext);

    /* Print the ciphertext */
    printf("Ciphertext: ");
    for (int i = 0; i < ciphertext_len; i++)
        printf("%02x", ciphertext[i]);
     printf("\n");

    /* Decrypt the ciphertext */
    unsigned char decryptedtext[1024];
    int decryptedtext_len = decrypt(ciphertext, ciphertext_len, key, iv, decryptedtext);

    /* Print the decryptedtext */
    printf("Decryptedtext: %s\n", decryptedtext);
    return 0;
}