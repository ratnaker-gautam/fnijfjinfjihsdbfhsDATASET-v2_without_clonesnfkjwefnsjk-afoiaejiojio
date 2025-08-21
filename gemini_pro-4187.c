//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

/*
 * Encrypt data using AES-256-CBC encryption
 *
 * @param data: the data to be encrypted
 * @param data_len: the length of the data
 * @param key: the encryption key
 * @param key_len: the length of the key
 * @param iv: the initialization vector
 * @param iv_len: the length of the initialization vector
 * @param encrypted: the buffer to store the encrypted data
 * @param encrypted_len: the pointer to the length of the encrypted data
 *
 * @return: 0 on success, -1 on failure
 */
int encrypt(const unsigned char *data, size_t data_len, const unsigned char *key, size_t key_len, const unsigned char *iv, size_t iv_len, unsigned char **encrypted, size_t *encrypted_len)
{
    int ret = -1;
    EVP_CIPHER_CTX *ctx = NULL;
    unsigned char *ciphertext = NULL;
    int ciphertext_len = 0;

    /* Create and initialize the context */
    if ((ctx = EVP_CIPHER_CTX_new()) == NULL) {
        goto err;
    }

    /* Initialize the encryption operation */
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv) != 1) {
        goto err;
    }

    /* Determine the output buffer size */
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 0, NULL) != 1) {
        goto err;
    }
    ciphertext_len = data_len + EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 0, NULL);

    /* Allocate the output buffer */
    if ((ciphertext = malloc(ciphertext_len)) == NULL) {
        goto err;
    }

    /* Encrypt the data */
    if (EVP_EncryptUpdate(ctx, ciphertext, &ciphertext_len, data, data_len) != 1) {
        goto err;
    }
    if (EVP_EncryptFinal_ex(ctx, ciphertext + data_len, &ciphertext_len) != 1) {
        goto err;
    }

    /* Set the encrypted data and its length */
    *encrypted = ciphertext;
    *encrypted_len = ciphertext_len;

    /* Clean up */
    EVP_CIPHER_CTX_free(ctx);

    return 0;

err:
    if (ctx) {
        EVP_CIPHER_CTX_free(ctx);
    }
    if (ciphertext) {
        free(ciphertext);
    }
    return ret;
}

/*
 * Decrypt data using AES-256-CBC decryption
 *
 * @param encrypted: the data to be decrypted
 * @param encrypted_len: the length of the encrypted data
 * @param key: the decryption key
 * @param key_len: the length of the key
 * @param iv: the initialization vector
 * @param iv_len: the length of the initialization vector
 * @param decrypted: the buffer to store the decrypted data
 * @param decrypted_len: the pointer to the length of the decrypted data
 *
 * @return: 0 on success, -1 on failure
 */
int decrypt(const unsigned char *encrypted, size_t encrypted_len, const unsigned char *key, size_t key_len, const unsigned char *iv, size_t iv_len, unsigned char **decrypted, size_t *decrypted_len)
{
    int ret = -1;
    EVP_CIPHER_CTX *ctx = NULL;
    unsigned char *plaintext = NULL;
    int plaintext_len = 0;

    /* Create and initialize the context */
    if ((ctx = EVP_CIPHER_CTX_new()) == NULL) {
        goto err;
    }

    /* Initialize the decryption operation */
    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv) != 1) {
        goto err;
    }

    /* Determine the output buffer size */
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 0, NULL) != 1) {
        goto err;
    }
    plaintext_len = encrypted_len - EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 0, NULL);

    /* Allocate the output buffer */
    if ((plaintext = malloc(plaintext_len)) == NULL) {
        goto err;
    }

    /* Decrypt the data */
    if (EVP_DecryptUpdate(ctx, plaintext, &plaintext_len, encrypted, encrypted_len) != 1) {
        goto err;
    }
    if (EVP_DecryptFinal_ex(ctx, plaintext + plaintext_len, &plaintext_len) != 1) {
        goto err;
    }

    /* Set the decrypted data and its length */
    *decrypted = plaintext;
    *decrypted_len = plaintext_len;

    /* Clean up */
    EVP_CIPHER_CTX_free(ctx);

    return 0;

err:
    if (ctx) {
        EVP_CIPHER_CTX_free(ctx);
    }
    if (plaintext) {
        free(plaintext);
    }
    return ret;
}

int main(int argc, char **argv)
{
    int ret = -1;
    unsigned char *key = NULL;
    size_t key_len = 0;
    unsigned char *iv = NULL;
    size_t iv_len = 0;
    unsigned char *data = NULL;
    size_t data_len = 0;
    unsigned char *encrypted = NULL;
    size_t encrypted_len = 0;
    unsigned char *decrypted = NULL;
    size_t decrypted_len = 0;

    /* Parse the command line arguments */
    if (argc != 5) {
        fprintf(stderr, "Usage: %s key iv data\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Read the key */
    key_len = strlen(argv[1]);
    key = malloc(key_len);
    if (key == NULL) {
        fprintf(stderr, "Error: malloc() failed\n");
        return EXIT_FAILURE;
    }
    memcpy(key, argv[1], key_len);

    /* Read the initialization vector */
    iv_len = strlen(argv[2]);
    iv = malloc(iv_len);
    if (iv == NULL) {
        fprintf(stderr, "Error: malloc() failed\n");
        goto err;
    }
    memcpy(iv, argv[2], iv_len);

    /* Read the data */
    data_len = strlen(argv[3]);
    data = malloc(data_len);
    if (data == NULL) {
        fprintf(stderr, "Error: malloc() failed\n");
        goto err;
    }
    memcpy(data, argv[3], data_len);

    /* Encrypt the data */
    if (encrypt(data, data_len, key, key_len, iv, iv_len, &encrypted, &encrypted_len) != 0) {
        fprintf(stderr, "Error: encrypt() failed\n");
        goto err;
    }

    /* Decrypt the data */
    if (decrypt(encrypted, encrypted_len, key, key_len, iv, iv_len, &decrypted, &decrypted_len) != 0) {
        fprintf(stderr, "Error: decrypt() failed\n");
        goto err;
    }

    /* Check if the decrypted data matches the original data */
    if (memcmp(data, decrypted, decrypted_len) != 0) {
        fprintf(stderr, "Error: Decrypted data does not match original data\n");
        goto err;
    }

    /* Clean up */
    free(key);
    free(iv);
    free(data);
    free(encrypted);
    free(decrypted);

    return EXIT_SUCCESS;

err:
    if (key) {
        free(key);
    }
    if (iv) {
        free(iv);
    }
    if (data) {
        free(data);
    }
    if (encrypted) {
        free(encrypted);
    }
    if (decrypted) {
        free(decrypted);
    }
    return EXIT_FAILURE;
}