//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: secure
#include <stdio.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#define KEY_LENGTH 32
#define IV_LENGTH 16

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    char message[100];
    char key[KEY_LENGTH];
    char iv[IV_LENGTH];
    int key_len = KEY_LENGTH;
    int iv_len = IV_LENGTH;
    int encrypt = 1;
    int out_len;

    printf("Enter message to encrypt (max 100 characters): ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0;

    printf("Enter encryption key (32 bytes): ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = 0;

    if (strlen(key) != KEY_LENGTH) {
        fprintf(stderr, "Invalid key length. Key must be %d bytes.\n", KEY_LENGTH);
        return EXIT_FAILURE;
    }

    RAND_bytes(iv, IV_LENGTH);

    EVP_CIPHER_CTX *ctx;
    int ret = EVP_EncryptInit_ex(&ctx, EVP_aes_256_cbc(), NULL, key, iv);

    if (ret != 1) {
        die("Error initializing encryption.");
    }

    ret = EVP_EncryptUpdate(ctx, NULL, &out_len, message, strlen(message));

    if (ret != 1) {
        die("Error encrypting message.");
    }

    char encrypted[out_len + strlen(message) + IV_LENGTH];
    ret = EVP_EncryptFinal_ex(ctx, encrypted, &out_len);

    if (ret != 1) {
        die("Error finalizing encryption.");
    }

    printf("Encrypted message: %s\n", encrypted);

    EVP_CIPHER_CTX_free(ctx);

    return EXIT_SUCCESS;
}