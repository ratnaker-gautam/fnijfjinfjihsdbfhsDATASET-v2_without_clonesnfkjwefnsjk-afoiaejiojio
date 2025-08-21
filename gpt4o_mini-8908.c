//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>

#define THREAD_COUNT 2

typedef struct {
    RSA *rsa;
    unsigned char *message;
    unsigned char *encrypted;
    int encrypted_length;
    unsigned char *decrypted;
    int decrypted_length;
} thread_data_t;

void *generate_keys(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    data->rsa = RSA_generate_key(2048, RSA_F4, NULL, NULL);
    if (data->rsa == NULL) {
        fprintf(stderr, "Error generating RSA keys\n");
        pthread_exit(NULL);
    }
    pthread_exit(NULL);
}

void *encrypt_message(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    data->encrypted_length = RSA_public_encrypt(strlen((char *)data->message), 
                                                 data->message, 
                                                 data->encrypted, 
                                                 data->rsa, 
                                                 RSA_PKCS1_OAEP_PADDING);
    if (data->encrypted_length == -1) {
        fprintf(stderr, "Error during encryption\n");
        pthread_exit(NULL);
    }
    pthread_exit(NULL);
}

void *decrypt_message(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    data->decrypted_length = RSA_private_decrypt(data->encrypted_length, 
                                                  data->encrypted, 
                                                  data->decrypted, 
                                                  data->rsa, 
                                                  RSA_PKCS1_OAEP_PADDING);
    if (data->decrypted_length == -1) {
        fprintf(stderr, "Error during decryption\n");
        pthread_exit(NULL);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[THREAD_COUNT];
    thread_data_t data;
    data.message = (unsigned char *)"Hello, World!";
    data.encrypted = (unsigned char *)malloc(RSA_size(data.rsa));
    data.decrypted = (unsigned char *)malloc(RSA_size(data.rsa));

    // Generate keys in a separate thread
    pthread_create(&threads[0], NULL, generate_keys, (void *)&data);
    pthread_join(threads[0], NULL);

    // Encrypt the message
    pthread_create(&threads[1], NULL, encrypt_message, (void *)&data);
    pthread_join(threads[1], NULL);
    
    printf("Encrypted Length: %d\n", data.encrypted_length);

    // Decrypt the message
    pthread_create(&threads[1], NULL, decrypt_message, (void *)&data);
    pthread_join(threads[1], NULL);
    
    printf("Decrypted: %.*s\n", data.decrypted_length, data.decrypted);

    // Clean up
    RSA_free(data.rsa);
    free(data.encrypted);
    free(data.decrypted);

    return 0;
}