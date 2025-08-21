//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define SAMPLE_SIZE 1024

// Global variables
int quit = 0;
pthread_mutex_t lock;

void process_audio(void *arg) {
    int i;
    float *buffer = (float *) arg;

    // Apply some audio processing
    for (i = 0; i < SAMPLE_SIZE; i++) {
        buffer[i] += sin(i * 2 * M_PI / SAMPLE_RATE);
    }
}

void *thread_func(void *arg) {
    int i;
    float *buffer = (float *) arg;

    // Lock the mutex to ensure only one thread is accessing the buffer at a time
    pthread_mutex_lock(&lock);

    // Process the audio
    process_audio(buffer);

    // Unlock the mutex
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(int argc, char *argv[]) {
    int i;
    pthread_t threads[4];
    float buffer[SAMPLE_SIZE];

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Create 4 threads
    for (i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &buffer);
    }

    // Wait for all threads to finish
    for (i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&lock);

    return 0;
}