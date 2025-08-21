//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: accurate
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
    // Generate a 2048-bit RSA key pair
    RSA *key = RSA_new();
    BIGNUM *e = BN_new();
    BN_set_word(e, RSA_F4);
    int result = RSA_generate_key_ex(key, 2048, e, NULL);
    BN_free(e);
    if (result != 1) {
        fprintf(stderr, "Error generating RSA key pair\n");
        return EXIT_FAILURE;
    }

    // Convert the key pair to PEM format
    BIO *bio = BIO_new(BIO_s_mem());
    PEM_write_bio_RSAPrivateKey(bio, key, NULL, NULL, 0, NULL, NULL);
    char *pem = NULL;
    long pem_len = BIO_get_mem_data(bio, &pem);
    BIO_free(bio);

    // Write the private key to a file
    FILE *fp = fopen("private.pem", "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening private key file\n");
        return EXIT_FAILURE;
    }
    fwrite(pem, pem_len, 1, fp);
    fclose(fp);

    // Convert the public key to PEM format
    bio = BIO_new(BIO_s_mem());
    PEM_write_bio_RSAPublicKey(bio, key);
    pem = NULL;
    pem_len = BIO_get_mem_data(bio, &pem);
    BIO_free(bio);

    // Write the public key to a file
    fp = fopen("public.pem", "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening public key file\n");
        return EXIT_FAILURE;
    }
    fwrite(pem, pem_len, 1, fp);
    fclose(fp);

    // Free the RSA key pair
    RSA_free(key);

    return EXIT_SUCCESS;
}