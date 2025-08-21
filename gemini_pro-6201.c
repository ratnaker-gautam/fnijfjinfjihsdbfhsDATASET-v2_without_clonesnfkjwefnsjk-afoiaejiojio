//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/bn.h>
#include <openssl/pem.h>
#include <openssl/err.h>

int main(int argc, char *argv[]) {
    // Check if the user provided the necessary arguments.
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <private key file> <public key file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load the private key from the file.
    FILE *privkey_file = fopen(argv[1], "r");
    if (privkey_file == NULL) {
        perror("Error opening private key file");
        return EXIT_FAILURE;
    }
    EVP_PKEY *privkey = PEM_read_PrivateKey(privkey_file, NULL, NULL, NULL);
    fclose(privkey_file);
    if (privkey == NULL) {
        fprintf(stderr, "Error loading private key\n");
        return EXIT_FAILURE;
    }

    // Load the public key from the file.
    FILE *pubkey_file = fopen(argv[2], "r");
    if (pubkey_file == NULL) {
        perror("Error opening public key file");
        return EXIT_FAILURE;
    }
    EVP_PKEY *pubkey = PEM_read_PUBKEY(pubkey_file, NULL, NULL, NULL);
    fclose(pubkey_file);
    if (pubkey == NULL) {
        fprintf(stderr, "Error loading public key\n");
        return EXIT_FAILURE;
    }

    // Generate a random message.
    unsigned char message[1024];
    int message_len = sizeof(message);
    RAND_bytes(message, message_len);

    // Encrypt the message using the public key.
    unsigned char ciphertext[1024];
    int ciphertext_len = sizeof(ciphertext);
    if (EVP_PKEY_encrypt(pubkey, ciphertext, &ciphertext_len, message, message_len) != 1) {
        fprintf(stderr, "Error encrypting message\n");
        return EXIT_FAILURE;
    }

    // Decrypt the message using the private key.
    unsigned char plaintext[1024];
    int plaintext_len = sizeof(plaintext);
    if (EVP_PKEY_decrypt(privkey, plaintext, &plaintext_len, ciphertext, ciphertext_len) != 1) {
        fprintf(stderr, "Error decrypting message\n");
        return EXIT_FAILURE;
    }

    // Check if the decrypted message matches the original message.
    if (memcmp(message, plaintext, message_len) != 0) {
        fprintf(stderr, "Decrypted message does not match original message\n");
        return EXIT_FAILURE;
    }

    // Output the decrypted message.
    printf("Decrypted message: %s\n", plaintext);

    // Cleanup.
    EVP_PKEY_free(privkey);
    EVP_PKEY_free(pubkey);

    return EXIT_SUCCESS;
}