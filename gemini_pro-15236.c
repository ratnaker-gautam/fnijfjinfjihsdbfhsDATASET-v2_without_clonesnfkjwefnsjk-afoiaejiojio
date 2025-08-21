//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>

#define KEY_LENGTH 1024

int main()
{
    // Generate RSA key pair
    RSA *rsa = RSA_new();
    BIGNUM *e = BN_new();
    BN_set_word(e, RSA_F4);
    int ret = RSA_generate_key_ex(rsa, KEY_LENGTH, e, NULL);
    if (ret != 1) {
        ERR_print_errors_fp(stderr);
        RSA_free(rsa);
        BN_free(e);
        return EXIT_FAILURE;
    }

    // Export public key to PEM string
    BIO *bio = BIO_new(BIO_s_mem());
    PEM_write_bio_RSA_PUBKEY(bio, rsa);
    char *pub_key = NULL;
    long pub_len = BIO_get_mem_data(bio, &pub_key);
    BIO_free(bio);

    // Export private key to PEM string
    bio = BIO_new(BIO_s_mem());
    PEM_write_bio_RSAPrivateKey(bio, rsa, NULL, NULL, 0, NULL, NULL);
    char *priv_key = NULL;
    long priv_len = BIO_get_mem_data(bio, &priv_key);
    BIO_free(bio);

    // Print public and private keys
    printf("Public key (%ld bytes):\n%s\n", pub_len, pub_key);
    printf("Private key (%ld bytes):\n%s\n", priv_len, priv_key);

    // Clean up
    RSA_free(rsa);
    BN_free(e);
    free(pub_key);
    free(priv_key);

    return EXIT_SUCCESS;
}