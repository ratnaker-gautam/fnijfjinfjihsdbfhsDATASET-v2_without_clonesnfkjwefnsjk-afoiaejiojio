//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/err.h>
#include <openssl/pem.h>

int main(int argc, char **argv)
{
    // Check arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <private_key.pem>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read private key
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening private key file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }
    EVP_PKEY *key = PEM_read_PrivateKey(fp, NULL, NULL, NULL);
    fclose(fp);
    if (key == NULL) {
        fprintf(stderr, "Error reading private key: %s\n", ERR_error_string(ERR_get_error(), NULL));
        return EXIT_FAILURE;
    }

    // Prepare message data
    char *message = "This is a secret message.";
    int message_len = strlen(message);

    // Encrypt message
    unsigned char *encrypted_message = malloc(EVP_PKEY_size(key));
    int encrypted_message_len = 0;
    int rc = EVP_PKEY_encrypt(key, encrypted_message, &encrypted_message_len, (unsigned char *)message, message_len);
    if (rc != 1) {
        fprintf(stderr, "Error encrypting message: %s\n", ERR_error_string(ERR_get_error(), NULL));
        EVP_PKEY_free(key);
        free(encrypted_message);
        return EXIT_FAILURE;
    }

    // Print encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < encrypted_message_len; i++) {
        printf("%02X", encrypted_message[i]);
    }
    printf("\n");

    // Clean up
    EVP_PKEY_free(key);
    free(encrypted_message);

    return EXIT_SUCCESS;
}