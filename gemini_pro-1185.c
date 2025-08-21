//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_THREADS 4

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to wait for threads to finish
pthread_cond_t cond;

// Shared data
char *plaintext;
char *ciphertext;
int plaintext_len;
int ciphertext_len;

// Thread function
void *thread_func(void *arg) {
    int thread_id = (int)arg;

    // Calculate the start and end indices for this thread
    int start = thread_id * plaintext_len / NUM_THREADS;
    int end = (thread_id + 1) * plaintext_len / NUM_THREADS;

    // Encrypt the plaintext using a simple XOR cipher
    for (int i = start; i < end; i++) {
        pthread_mutex_lock(&mutex);
        ciphertext[i] = plaintext[i] ^ 'K';
        pthread_mutex_unlock(&mutex);
    }

    // Signal that this thread is finished
    pthread_cond_signal(&cond);

    return NULL;
}

int main() {
    // Initialize shared data
    plaintext = "Hello, world!";
    plaintext_len = strlen(plaintext);
    ciphertext = malloc(plaintext_len);
    ciphertext_len = plaintext_len;

    // Initialize mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    // Wait for threads to finish
    pthread_cond_wait(&cond, &mutex);

    // Print the encrypted ciphertext
    printf("Ciphertext: %s\n", ciphertext);

    // Cleanup
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);
    free(ciphertext);

    return 0;
}