//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>

#define KEYSIZE 2048
#define PUB_EXP   3
#define MAX_MESSAGE_LENGTH 256

void handleErrors() {
    ERR_print_errors_fp(stderr);
    abort();
}

RSA *generate_keypair() {
    RSA *rsa = RSA_generate_key(KEYSIZE, PUB_EXP, NULL, NULL);
    if (rsa == NULL) {
        handleErrors();
    }
    return rsa;
}

void save_public_key(RSA *rsa, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Unable to open file for public key");
        exit(EXIT_FAILURE);
    }
    if (PEM_write_RSAPublicKey(fp, rsa) != 1) {
        fclose(fp);
        handleErrors();
    }
    fclose(fp);
}

void save_private_key(RSA *rsa, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Unable to open file for private key");
        exit(EXIT_FAILURE);
    }
    if (PEM_write_RSAPrivateKey(fp, rsa, NULL, NULL, 0, NULL, NULL) != 1) {
        fclose(fp);
        handleErrors();
    }
    fclose(fp);
}

void load_public_key(RSA **rsa, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Unable to open public key file");
        exit(EXIT_FAILURE);
    }
    *rsa = PEM_read_RSAPublicKey(fp, NULL, NULL, NULL);
    if (*rsa == NULL) {
        fclose(fp);
        handleErrors();
    }
    fclose(fp);
}

void encrypt_message(RSA *rsa, const char *message, unsigned char *encrypted) {
    int result = RSA_public_encrypt(strlen(message) + 1, (unsigned char*)message,
                                    encrypted, rsa, RSA_PKCS1_OAEP_PADDING);
    if (result == -1) {
        handleErrors();
    }
}

void load_private_key(RSA **rsa, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Unable to open private key file");
        exit(EXIT_FAILURE);
    }
    *rsa = PEM_read_RSAPrivateKey(fp, NULL, NULL, NULL);
    if (*rsa == NULL) {
        fclose(fp);
        handleErrors();
    }
    fclose(fp);
}

void decrypt_message(RSA *rsa, unsigned char *encrypted, unsigned char *decrypted) {
    int result = RSA_private_decrypt(RSA_size(rsa), encrypted, decrypted, rsa, RSA_PKCS1_OAEP_PADDING);
    if (result == -1) {
        handleErrors();
    }
}

int main() {
    RSA *rsa = generate_keypair();

    // Save the keys to files
    save_public_key(rsa, "public_key.pem");
    save_private_key(rsa, "private_key.pem");

    // Example message
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    unsigned char encrypted[KEYSIZE / 8];
    encrypt_message(rsa, message, encrypted);
    printf("Message encrypted successfully.\n");

    // Decrypt the message
    RSA *rsa_private;
    load_private_key(&rsa_private, "private_key.pem");

    unsigned char decrypted[MAX_MESSAGE_LENGTH];
    decrypt_message(rsa_private, encrypted, decrypted);
    printf("Decrypted message: %s\n", decrypted);

    RSA_free(rsa);
    RSA_free(rsa_private);
    return 0;
}