//GEMINI-pro DATASET v1.0 Category: File handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Global variables
pthread_mutex_t file_lock;
FILE *fp;

// Thread function to write to the file
void *write_to_file(void *arg) {
    int i;
    char *data = (char *)arg;

    // Acquire lock
    pthread_mutex_lock(&file_lock);

    // Write to the file
    for (i = 0; i < 10000; i++) {
        fprintf(fp, "%s %d\n", data, i);
    }

    // Release lock
    pthread_mutex_unlock(&file_lock);

    return NULL;
}

int main() {
    int i;
    pthread_t tid[10];

    // Open the file for writing
    fp = fopen("data.txt", "w");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Initialize the mutex
    pthread_mutex_init(&file_lock, NULL);

    // Create the threads
    for (i = 0; i < 10; i++) {
        if (pthread_create(&tid[i], NULL, write_to_file, (void *)("Thread")) != 0) {
            perror("Error creating thread");
            return EXIT_FAILURE;
        }
    }

    // Join the threads
    for (i = 0; i < 10; i++) {
        if (pthread_join(tid[i], NULL) != 0) {
            perror("Error joining thread");
            return EXIT_FAILURE;
        }
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}