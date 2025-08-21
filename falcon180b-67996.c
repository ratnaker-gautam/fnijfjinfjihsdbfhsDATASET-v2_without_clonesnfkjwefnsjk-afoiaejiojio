//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <openssl/sha.h>

#define NUM_THREADS 4
#define DATA_SIZE 1024

typedef struct {
    char *data;
    int data_size;
    unsigned char digest[SHA256_DIGEST_LENGTH];
} ThreadData;

void *hash_thread(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, data->data, data->data_size);
    SHA256_Final(data->digest, &ctx);
    pthread_exit(0);
}

int main() {
    char *data = "This is a test of a cryptographic hash function in C.";
    int data_size = strlen(data);
    ThreadData threads[NUM_THREADS];
    pthread_t thread_ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        threads[i].data = data;
        threads[i].data_size = data_size / NUM_THREADS;
        memset(threads[i].digest, 0, SHA256_DIGEST_LENGTH);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&thread_ids[i], NULL, hash_thread, &threads[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d digest: ", i);
        for (int j = 0; j < SHA256_DIGEST_LENGTH; j++) {
            printf("%02x", threads[i].digest[j]);
        }
        printf("\n");
    }

    return 0;
}