//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/bn.h>
#include <openssl/rsa.h>

// Generate a new RSA key pair
RSA *generate_rsa_keypair(int key_length) {
    RSA *rsa = RSA_new();
    BIGNUM *bne = BN_new();
    BN_set_word(bne, RSA_F4);
    RSA_generate_key_ex(rsa, key_length, bne, NULL);
    BN_free(bne);
    return rsa;
}

// Encrypt data using a public key
unsigned char *encrypt_data(RSA *public_key, unsigned char *data, int data_len, int *encrypted_len) {
    int rsa_size = RSA_size(public_key);
    unsigned char *encrypted_data = malloc(rsa_size);
    if (RSA_public_encrypt(data_len, data, encrypted_data, public_key, RSA_PKCS1_OAEP_PADDING) != 1) {
        free(encrypted_data);
        return NULL;
    }
    *encrypted_len = rsa_size;
    return encrypted_data;
}

// Decrypt data using a private key
unsigned char *decrypt_data(RSA *private_key, unsigned char *encrypted_data, int encrypted_len, int *decrypted_len) {
    int rsa_size = RSA_size(private_key);
    unsigned char *decrypted_data = malloc(rsa_size);
    if (RSA_private_decrypt(encrypted_len, encrypted_data, decrypted_data, private_key, RSA_PKCS1_OAEP_PADDING) != rsa_size) {
        free(decrypted_data);
        return NULL;
    }
    *decrypted_len = rsa_size;
    return decrypted_data;
}

// Free the RSA key pair
void free_rsa_keypair(RSA *rsa) {
    RSA_free(rsa);
}

int main() {
    RSA *public_key = generate_rsa_keypair(2048);
    RSA *private_key = generate_rsa_keypair(2048);

    // Encrypt some data
    unsigned char *data = (unsigned char *)"Hello, world!";
    int data_len = strlen(data);
    int encrypted_len;
    unsigned char *encrypted_data = encrypt_data(public_key, data, data_len, &encrypted_len);

    // Decrypt the data
    int decrypted_len;
    unsigned char *decrypted_data = decrypt_data(private_key, encrypted_data, encrypted_len, &decrypted_len);

    // Print the decrypted data
    printf("Decrypted data: %s\n", decrypted_data);

    // Free the allocated memory
    free(encrypted_data);
    free(decrypted_data);
    free_rsa_keypair(public_key);
    free_rsa_keypair(private_key);

    return 0;
}