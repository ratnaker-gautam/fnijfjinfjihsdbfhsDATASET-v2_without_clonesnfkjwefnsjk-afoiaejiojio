//Falcon-180B DATASET v1.0 Category: Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THREADS 10
#define KEY_LENGTH 16
#define BLOCK_SIZE 16

typedef struct {
    char *plain_text;
    char *cipher_text;
    int thread_id;
} thread_data_t;

void *encrypt_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char *plain_text = data->plain_text;
    char *cipher_text = data->cipher_text;
    int thread_id = data->thread_id;

    char key[KEY_LENGTH];
    srand(time(NULL) + thread_id);
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }

    for (int i = 0; i < strlen(plain_text); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, plain_text + i, BLOCK_SIZE);
        block[BLOCK_SIZE - 1] = '\0';

        char *encrypted_block = malloc(strlen(block) + 1);
        for (int j = 0; j < strlen(block); j++) {
            if (isalpha(block[j])) {
                encrypted_block[j] = key[(int) block[j] - 65] ^ block[j];
            } else {
                encrypted_block[j] = block[j];
            }
        }
        encrypted_block[strlen(block)] = '\0';

        strcat(cipher_text, encrypted_block);
    }

    return NULL;
}

int main() {
    char plain_text[1000] = "This is a secret message that needs to be encrypted.";
    char *cipher_text = malloc(strlen(plain_text) + 1);
    cipher_text[0] = '\0';

    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].plain_text = plain_text;
        data[i].cipher_text = cipher_text;
        data[i].thread_id = i;

        pthread_create(&threads[i], NULL, encrypt_thread, (void *) &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Encrypted message: %s\n", cipher_text);

    return 0;
}