//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define NUM_THREADS 4
#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1024
#define MAX_ENCRYPTED_LENGTH (MAX_MESSAGE_LENGTH + 16)
#define ALPHABET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted[MAX_ENCRYPTED_LENGTH];
} thread_data_t;

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < strlen(ALPHABET); i++) {
        key[i] = ALPHABET[rand() % strlen(ALPHABET)];
    }
    key[strlen(ALPHABET)] = '\0';
}

void encrypt(char* key, char* message, char* encrypted) {
    int message_length = strlen(message);
    int encrypted_length = message_length + 16;
    int key_index = 0;
    for (int i = 0; i < message_length; i++) {
        encrypted[i] = message[i] ^ key[key_index];
        key_index = (key_index + 1) % strlen(key);
    }
    encrypted[message_length] = '\0';
}

void* thread_encrypt(void* data) {
    thread_data_t* thread_data = (thread_data_t*)data;
    encrypt(thread_data->key, thread_data->message, thread_data->encrypted);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        generate_key(thread_data[i].key);
        sprintf(thread_data[i].message, "Thread %d message", i);
        pthread_create(&threads[i], NULL, thread_encrypt, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d encrypted message: %s\n", i, thread_data[i].encrypted);
    }

    return 0;
}