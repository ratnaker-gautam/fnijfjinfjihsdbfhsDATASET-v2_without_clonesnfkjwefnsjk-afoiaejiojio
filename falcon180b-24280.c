//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 1024
#define HASH_LENGTH 32

typedef struct {
    char *input;
    unsigned char hash[HASH_LENGTH];
} thread_data_t;

void *hash_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    unsigned char *hash = data->hash;
    const char *input = data->input;
    int i = 0;

    while (i < BUFFER_SIZE && input[i]!= '\0') {
        hash[i % HASH_LENGTH] += input[i];
        i++;
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    char input[NUM_THREADS][BUFFER_SIZE];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        sprintf(input[i], "Thread %d", i + 1);
        data[i].input = input[i];
        data[i].hash[0] = i + 1;
        pthread_create(&threads[i], NULL, hash_thread, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d hash: ", i + 1);
        for (int j = 0; j < HASH_LENGTH; j++) {
            printf("%02x", data[i].hash[j]);
        }
        printf("\n");
    }

    return 0;
}