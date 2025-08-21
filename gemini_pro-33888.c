//GEMINI-pro DATASET v1.0 Category: Hexadecimal Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Thread function to convert a hexadecimal number to decimal
void *hex_to_dec(void *arg) {
    // Lock the mutex to protect shared data
    pthread_mutex_lock(&mutex);

    // Get the hexadecimal number to convert
    char *hex_number = (char *)arg;

    // Convert the hexadecimal number to decimal
    int dec_number = strtol(hex_number, NULL, 16);

    // Print the decimal number
    printf("%s = %d\n", hex_number, dec_number);

    // Unlock the mutex to release the lock
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create a thread pool
    pthread_t threads[10];

    // Create threads to convert hexadecimal numbers to decimal
    for (int i = 0; i < 10; i++) {
        // Create a thread to convert a hexadecimal number to decimal
        pthread_create(&threads[i], NULL, hex_to_dec, "1A");
    }

    // Join the threads to wait for them to finish
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}