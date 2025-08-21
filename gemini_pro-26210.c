//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 4

typedef struct {
    char *plaintext;
    int key;
    int num_chars;
    char *ciphertext;
} encryption_task;

void *encrypt_task(void *args) {
    encryption_task *task = (encryption_task *)args;
    char *ciphertext = malloc(task->num_chars + 1);
    for (int i = 0; i < task->num_chars; i++) {
        ciphertext[i] = (task->plaintext[i] + task->key) % 256;
    }
    ciphertext[task->num_chars] = '\0';
    task->ciphertext = ciphertext;
    return NULL;
}

int main() {
    char *plaintext = "Hello, world!";
    int key = 3;
    int num_chars = strlen(plaintext);
    encryption_task tasks[NUM_THREADS];

    // Divide the plaintext into chunks and create tasks
    int chunk_size = num_chars / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        tasks[i].plaintext = plaintext + i * chunk_size;
        tasks[i].key = key;
        tasks[i].num_chars = chunk_size;
        tasks[i].ciphertext = NULL;
    }

    // Create threads and encrypt the chunks
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt_task, &tasks[i]);
    }

    // Join threads and concatenate the ciphertext chunks
    char *ciphertext = malloc(num_chars + 1);
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        strcat(ciphertext, tasks[i].ciphertext);
        free(tasks[i].ciphertext);
    }

    ciphertext[num_chars] = '\0';

    // Print the ciphertext
    printf("Ciphertext: %s\n", ciphertext);

    free(ciphertext);
    return 0;
}