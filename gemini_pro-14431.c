//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: unmistakable
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>

// Function to generate an RSA key pair
RSA *generate_RSA_key_pair(int bits) {
    RSA *rsa = NULL;
    BIGNUM *e = BN_new();

    // Generate the RSA key pair
    rsa = RSA_new();
    BN_set_word(e, RSA_F4);
    if (RSA_generate_key_ex(rsa, bits, e, NULL) != 1) {
        ERR_print_errors_fp(stderr);
        RSA_free(rsa);
        BN_free(e);
        return NULL;
    }

    // Free the BIGNUM
    BN_free(e);

    return rsa;
}

// Function to encrypt data using an RSA public key
unsigned char *RSA_encrypt(RSA *key, unsigned char *data, int *data_len) {
    int rsa_len = RSA_size(key);
    unsigned char *encrypted_data = malloc(rsa_len);
    int encrypted_data_len;

    // Encrypt the data
    if (RSA_public_encrypt(*data_len, data, encrypted_data, key, RSA_PKCS1_OAEP_PADDING) != 1) {
        ERR_print_errors_fp(stderr);
        free(encrypted_data);
        return NULL;
    }

    // Update the data length
    *data_len = rsa_len;

    return encrypted_data;
}

// Function to decrypt data using an RSA private key
unsigned char *RSA_decrypt(RSA *key, unsigned char *data, int *data_len) {
    int rsa_len = RSA_size(key);
    unsigned char *decrypted_data = malloc(rsa_len);
    int decrypted_data_len;

    // Decrypt the data
    if (RSA_private_decrypt(*data_len, data, decrypted_data, key, RSA_PKCS1_OAEP_PADDING) != 1) {
        ERR_print_errors_fp(stderr);
        free(decrypted_data);
        return NULL;
    }

    // Update the data length
    *data_len = decrypted_data_len;

    return decrypted_data;
}

// Function to write an RSA key to a file
int RSA_write_key(RSA *key, FILE *fp) {
    if (PEM_write_RSAPrivateKey(fp, key, NULL, NULL, 0, NULL, NULL) != 1) {
        ERR_print_errors_fp(stderr);
        return 0;
    }

    return 1;
}

// Function to read an RSA key from a file
RSA *RSA_read_key(FILE *fp) {
    RSA *key = NULL;

    // Read the key from the file
    key = PEM_read_RSAPrivateKey(fp, NULL, NULL, NULL);
    if (key == NULL) {
        ERR_print_errors_fp(stderr);
        return NULL;
    }

    return key;
}

// Main function
int main() {
    // Generate an RSA key pair
    RSA *key = generate_RSA_key_pair(2048);
    if (key == NULL) {
        return EXIT_FAILURE;
    }

    // Encrypt some data
    char *data = "This is some data to be encrypted";
    int data_len = strlen(data);
    unsigned char *encrypted_data = RSA_encrypt(key, (unsigned char *)data, &data_len);
    if (encrypted_data == NULL) {
        RSA_free(key);
        return EXIT_FAILURE;
    }

    // Decrypt the data
    unsigned char *decrypted_data = RSA_decrypt(key, encrypted_data, &data_len);
    if (decrypted_data == NULL) {
        free(encrypted_data);
        RSA_free(key);
        return EXIT_FAILURE;
    }

    // Print the decrypted data
    printf("%s\n", decrypted_data);

    // Free the data and the key
    free(encrypted_data);
    free(decrypted_data);
    RSA_free(key);

    return EXIT_SUCCESS;
}