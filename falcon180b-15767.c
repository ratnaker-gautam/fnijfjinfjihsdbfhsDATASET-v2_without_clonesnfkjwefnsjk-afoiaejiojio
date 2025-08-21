//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_KEY_SIZE 50
#define MAX_MESSAGE_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char message[MAX_MESSAGE_SIZE];
    char encrypted_message[MAX_MESSAGE_SIZE];
} ThreadData;

void *encrypt_message(void *param) {
    ThreadData *data = (ThreadData *) param;

    // Encryption algorithm
    int key_length = strlen(data->key);
    int message_length = strlen(data->message);
    for (int i = 0; i < message_length; i++) {
        char c = data->message[i];
        int key_index = i % key_length;
        data->encrypted_message[i] = c ^ data->key[key_index];
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    int num_threads = 0;
    char input[MAX_MESSAGE_SIZE];

    // Get user input
    printf("Enter message to encrypt: ");
    fgets(input, MAX_MESSAGE_SIZE, stdin);
    strcpy(data[num_threads].message, input);

    // Get encryption key
    printf("Enter encryption key: ");
    fgets(data[num_threads].key, MAX_KEY_SIZE, stdin);

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, encrypt_message, (void *)&data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print encrypted message
    printf("Encrypted message: %s\n", data[0].encrypted_message);

    return 0;
}