//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <openssl/evp.h>

int main() {
    // Define the key pair
    RSA *key_pair = RSA_new();
    if (key_pair == NULL) {
        fprintf(stderr, "Error: unable to create RSA key pair.\n");
        return EXIT_FAILURE;
    }

    // Generate the key pair
    int key_size = 2048;
    int exponent = 65537;
    if (RSA_generate_key_ex(key_pair, key_size, exponent, NULL) != 1) {
        fprintf(stderr, "Error: unable to generate RSA key pair.\n");
        RSA_free(key_pair);
        return EXIT_FAILURE;
    }

    // Export the public key
    BIO *public_key_bio = BIO_new(BIO_s_mem());
    if (PEM_write_bio_RSA_PUBKEY(public_key_bio, key_pair) != 1) {
        fprintf(stderr, "Error: unable to export public key.\n");
        BIO_free(public_key_bio);
        RSA_free(key_pair);
        return EXIT_FAILURE;
    }

    // Get the public key in PEM format
    char *public_key_pem = NULL;
    long public_key_length = BIO_get_mem_data(public_key_bio, &public_key_pem);
    if (public_key_pem == NULL || public_key_length <= 0) {
        fprintf(stderr, "Error: unable to get public key in PEM format.\n");
        BIO_free(public_key_bio);
        RSA_free(key_pair);
        return EXIT_FAILURE;
    }

    // Print the public key
    printf("Public key:\n%s\n", public_key_pem);

    // Free the public key bio
    BIO_free(public_key_bio);

    // Export the private key
    BIO *private_key_bio = BIO_new(BIO_s_mem());
    if (PEM_write_bio_RSAPrivateKey(private_key_bio, key_pair, NULL, NULL, 0, NULL, NULL) != 1) {
        fprintf(stderr, "Error: unable to export private key.\n");
        BIO_free(private_key_bio);
        RSA_free(key_pair);
        return EXIT_FAILURE;
    }

    // Get the private key in PEM format
    char *private_key_pem = NULL;
    long private_key_length = BIO_get_mem_data(private_key_bio, &private_key_pem);
    if (private_key_pem == NULL || private_key_length <= 0) {
        fprintf(stderr, "Error: unable to get private key in PEM format.\n");
        BIO_free(private_key_bio);
        RSA_free(key_pair);
        return EXIT_FAILURE;
    }

    // Print the private key
    printf("Private key:\n%s\n", private_key_pem);

    // Free the private key bio
    BIO_free(private_key_bio);

    // Clean up
    RSA_free(key_pair);
    return EXIT_SUCCESS;
}