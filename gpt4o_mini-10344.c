//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>

#define KEY_SIZE 2048
#define EXPONENT 3
#define MESSAGE "Hello, this is a test message."
#define THREAD_COUNT 2

pthread_mutex_t mutex;

typedef struct {
    RSA *rsa;
    char *message;
    int thread_id;
} ThreadData;

void handleErrors() {
    ERR_print_errors_fp(stderr);
    abort();
}

void *encrypt_message(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    pthread_mutex_lock(&mutex);

    int encrypt_len = RSA_size(data->rsa);
    unsigned char *encrypted = malloc(encrypt_len);
    if (encrypted == NULL) {
        perror("Unable to allocate memory");
        pthread_mutex_unlock(&mutex);
        return NULL;
    }

    int result = RSA_public_encrypt(strlen(data->message) + 1, (unsigned char *)data->message, encrypted, data->rsa, RSA_PKCS1_OAEP_PADDING);
    if (result == -1) {
        handleErrors();
    }

    printf("Thread %d: Encrypted message (hex):", data->thread_id);
    for (int i = 0; i < result; i++) {
        printf(" %02x", encrypted[i]);
    }
    printf("\n");

    free(encrypted);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void *decrypt_message(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    pthread_mutex_lock(&mutex);

    int decrypt_len = RSA_size(data->rsa);
    unsigned char *decrypted = malloc(decrypt_len);
    if (decrypted == NULL) {
        perror("Unable to allocate memory");
        pthread_mutex_unlock(&mutex);
        return NULL;
    }

    // Let's simulate receiving an encrypted message by reusing the original message
    unsigned char *encrypted = malloc(decrypt_len);
    RSA_public_encrypt(strlen(data->message) + 1, (unsigned char *)data->message, encrypted, data->rsa, RSA_PKCS1_OAEP_PADDING);
    
    int result = RSA_private_decrypt(decrypt_len, encrypted, decrypted, data->rsa, RSA_PKCS1_OAEP_PADDING);
    if (result == -1) {
        handleErrors();
    }

    printf("Thread %d: Decrypted message: %s\n", data->thread_id, decrypted);
    
    free(encrypted);
    free(decrypted);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    pthread_t threads[THREAD_COUNT];
    RSA *rsa = RSA_generate_key(KEY_SIZE, EXPONENT, NULL, NULL);
    if (rsa == NULL) {
        handleErrors();
    }

    pthread_mutex_init(&mutex, NULL);

    ThreadData thread_data[THREAD_COUNT];
    
    // Creating encryption threads
    for (int i = 0; i < THREAD_COUNT / 2; i++) {
        thread_data[i].rsa = rsa;
        thread_data[i].message = MESSAGE;
        thread_data[i].thread_id = i + 1;

        if (pthread_create(&threads[i], NULL, encrypt_message, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Creating decryption threads
    for (int i = THREAD_COUNT / 2; i < THREAD_COUNT; i++) {
        thread_data[i].rsa = rsa;
        thread_data[i].message = MESSAGE;
        thread_data[i].thread_id = i + 1;

        if (pthread_create(&threads[i], NULL, decrypt_message, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Joining threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    RSA_free(rsa);
    pthread_mutex_destroy(&mutex);
    return 0;
}