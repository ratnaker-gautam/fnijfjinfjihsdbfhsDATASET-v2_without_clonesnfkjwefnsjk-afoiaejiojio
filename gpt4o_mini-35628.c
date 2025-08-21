//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/err.h>
#include <pthread.h>

#define AES_KEY_SIZE 256
#define AES_BLOCK_SIZE 16
#define BUFFER_SIZE 128

typedef struct {
    unsigned char *plaintext;
    unsigned char *ciphertext;
    unsigned char *key;
} aes_args;

void handle_errors(void) {
    ERR_print_errors_fp(stderr);
    abort();
}

void *encrypt_aes(void *args) {
    aes_args *aes_data = (aes_args *)args;
    AES_KEY encryptKey;
    unsigned char iv[AES_BLOCK_SIZE] = {0}; // Initialization vector
    int num_blocks = (strlen((char *)aes_data->plaintext) / AES_BLOCK_SIZE) + 1;

    if (AES_set_encrypt_key(aes_data->key, AES_KEY_SIZE, &encryptKey) < 0) {
        handle_errors();
    }

    for (int i = 0; i < num_blocks; i++) {
        AES_cbc_encrypt(aes_data->plaintext + (i * AES_BLOCK_SIZE), 
                        aes_data->ciphertext + (i * AES_BLOCK_SIZE), 
                        AES_BLOCK_SIZE, 
                        &encryptKey, iv, AES_ENCRYPT);
    }

    return NULL;
}

void *decrypt_aes(void *args) {
    aes_args *aes_data = (aes_args *)args;
    AES_KEY decryptKey;
    unsigned char iv[AES_BLOCK_SIZE] = {0}; // Initialization vector
    int num_blocks = (strlen((char *)aes_data->ciphertext) / AES_BLOCK_SIZE) + 1;

    if (AES_set_decrypt_key(aes_data->key, AES_KEY_SIZE, &decryptKey) < 0) {
        handle_errors();
    }

    for (int i = 0; i < num_blocks; i++) {
        AES_cbc_encrypt(aes_data->ciphertext + (i * AES_BLOCK_SIZE), 
                        aes_data->plaintext + (i * AES_BLOCK_SIZE), 
                        AES_BLOCK_SIZE, 
                        &decryptKey, iv, AES_DECRYPT);
    }

    return NULL;
}

int main() {
    unsigned char key[AES_KEY_SIZE / 8];
    unsigned char plaintext[BUFFER_SIZE] = "This is a secret message.";
    unsigned char ciphertext[BUFFER_SIZE] = {0};
    unsigned char decryptedtext[BUFFER_SIZE] = {0};

    // Generate key (In practice, use a secure method for key generation)
    memset(key, 0, sizeof(key));
    strncpy((char *)key, "This is a static key!!", AES_KEY_SIZE/8); // Example static key

    aes_args aes_data;
    aes_data.plaintext = plaintext;
    aes_data.ciphertext = ciphertext;
    aes_data.key = key;

    pthread_t enc_thread, dec_thread;

    // Start encryption thread
    pthread_create(&enc_thread, NULL, encrypt_aes, (void *)&aes_data);
    pthread_join(enc_thread, NULL);
    
    printf("Ciphertext: \n");
    for (int i = 0; i < BUFFER_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    // Reset plaintext for decryption
    memset(decryptedtext, 0, sizeof(decryptedtext));
    aes_data.plaintext = decryptedtext;

    // Start decryption thread
    pthread_create(&dec_thread, NULL, decrypt_aes, (void *)&aes_data);
    pthread_join(dec_thread, NULL);

    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}