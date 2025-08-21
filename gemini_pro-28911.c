//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: secure
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>

int main(int argc, char **argv) {
    // Initialize OpenSSL
    OpenSSL_add_all_algorithms();
    ERR_load_crypto_strings();

    // Generate a 2048-bit RSA key pair
    RSA *key = RSA_new();
    if (key == NULL) {
        ERR_print_errors_fp(stderr);
        return 1;
    }
    BIGNUM *e = BN_new();
    if (e == NULL) {
        ERR_print_errors_fp(stderr);
        RSA_free(key);
        return 1;
    }
    BN_set_word(e, RSA_F4);
    if (RSA_generate_key_ex(key, 2048, e, NULL) != 1) {
        ERR_print_errors_fp(stderr);
        BN_free(e);
        RSA_free(key);
        return 1;
    }
    BN_free(e);

    // Write the public key to a file
    FILE *fp = fopen("public.pem", "w");
    if (fp == NULL) {
        perror("fopen");
        RSA_free(key);
        return 1;
    }
    PEM_write_RSAPublicKey(fp, key);
    fclose(fp);

    // Write the private key to a file
    fp = fopen("private.pem", "w");
    if (fp == NULL) {
        perror("fopen");
        RSA_free(key);
        return 1;
    }
    PEM_write_RSAPrivateKey(fp, key, NULL, NULL, 0, NULL, NULL);
    fclose(fp);

    // Clean up
    RSA_free(key);
    OPENSSL_cleanup();

    return 0;
}