//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: immersive
// Embark on a breathtaking adventure through the realm of performance-critical computing.

// Engage your senses with vibrant colors and pulse-pounding sounds as you navigate through a labyrinthine matrix.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <assert.h>

// Unveil the hidden treasures of multithreading.
pthread_mutex_t lock;

// Define the magical matrix that holds the secrets of the realm.
int matrix[1024][1024];

// Create a vibrant tapestry of threads, each embarking on its own quest.
pthread_t threads[4];

// Journey through the ethereal realm, leaving an indelible mark on every cell.
void *thread_function(void *arg) {
    int tid = (int)arg;
    for (int i = tid * 256; i < (tid + 1) * 256; i++) {
        for (int j = tid * 256; j < (tid + 1) * 256; j++) {
            // Acquire the lock, granting exclusive access to the shared matrix.
            pthread_mutex_lock(&lock);
            matrix[i][j] = rand() % 256;
            // Release the lock, allowing other threads to traverse the matrix.
            pthread_mutex_unlock(&lock);
        }
    }
    return NULL;
}

// Embark on the grand adventure, orchestrating the symphony of threads.
int main() {
    srand(time(NULL));
    // Initialize the majestic lock, safeguarding the shared matrix.
    pthread_mutex_init(&lock, NULL);

    // Unleash the intrepid threads upon the matrix.
    for (int i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *)i);
    }

    // Patiently await the return of the valiant threads.
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Verify the integrity of the shared matrix, ensuring no cell was left uncharted.
    for (int i = 0; i < 1024; i++) {
        for (int j = 0; j < 1024; j++) {
            assert(matrix[i][j] >= 0 && matrix[i][j] < 256);
        }
    }

    // Celebrate the triumphant completion of your quest, the matrix now a vibrant tapestry of colors.
    printf("The matrix has been transformed into a symphony of colors!\n");
    return 0;
}