//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>

#define KEYSIZE 2048
#define PUB_EXP 3
#define THREAD_COUNT 5

typedef struct {
    int thread_id;
    RSA *rsa_keypair;
} thread_data_t;

void *encrypt_message(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    char *message = "Hello, this is a secret!";
    unsigned char *encrypted = malloc(RSA_size(data->rsa_keypair));
    int encrypted_length;

    // Encrypt the message
    encrypted_length = RSA_public_encrypt(strlen(message), (unsigned char *)message, encrypted, data->rsa_keypair, RSA_PKCS1_OAEP_PADDING);
    
    if (encrypted_length == -1) {
        fprintf(stderr, "Thread %d: Encryption failed: %s\n", data->thread_id, ERR_error_string(ERR_get_error(), NULL));
        free(encrypted);
        pthread_exit(NULL);
    }

    printf("Thread %d: Encrypted message:\n", data->thread_id);
    for (int i = 0; i < encrypted_length; i++) {
        printf("%02X ", encrypted[i]);
    }
    printf("\n");

    free(encrypted);
    pthread_exit(NULL);
}

void *decrypt_message(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    unsigned char encrypted_message[256] = {0};  // Dummy encrypted message
    char *decrypted = malloc(RSA_size(data->rsa_keypair));
    int decrypted_length;

    // Decrypt the message
    decrypted_length = RSA_private_decrypt(256, encrypted_message, (unsigned char *)decrypted, data->rsa_keypair, RSA_PKCS1_OAEP_PADDING);
    
    if (decrypted_length == -1) {
        fprintf(stderr, "Thread %d: Decryption failed: %s\n", data->thread_id, ERR_error_string(ERR_get_error(), NULL));
        free(decrypted);
        pthread_exit(NULL);
    }

    decrypted[decrypted_length] = '\0'; // Null terminate the decrypted string
    printf("Thread %d: Decrypted message: %s\n", data->thread_id, decrypted);

    free(decrypted);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[THREAD_COUNT];
    thread_data_t thread_data[THREAD_COUNT];
    RSA *rsa_keypair;

    // Generate RSA Keypair
    rsa_keypair = RSA_generate_key(KEYSIZE, PUB_EXP, NULL, NULL);
    if (rsa_keypair == NULL) {
        fprintf(stderr, "Key generation failed: %s\n", ERR_error_string(ERR_get_error(), NULL));
        return EXIT_FAILURE;
    }

    // Create Threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].rsa_keypair = rsa_keypair;

        if (i % 2 == 0) {
            pthread_create(&threads[i], NULL, encrypt_message, (void *)&thread_data[i]);
        } else {
            pthread_create(&threads[i], NULL, decrypt_message, (void *)&thread_data[i]);
        }
    }

    // Join Threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Free RSA Keypair
    RSA_free(rsa_keypair);
    return EXIT_SUCCESS;
}