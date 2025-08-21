//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

// Structure to store file information
typedef struct file_info {
    char *filename;
    size_t filesize;
} file_info;

// Mutex to protect the shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to signal when a thread has finished processing a file
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array to store the file information
file_info files[100];

// Index of the next file to be processed
int file_idx = 0;

// Function to be executed by each thread
void *backup_file(void *arg) {
    while (1) {
        // Acquire the mutex lock
        pthread_mutex_lock(&mutex);

        // Check if there are any more files to be processed
        if (file_idx >= 100) {
            // No more files to be processed, signal the main thread and unlock the mutex
            pthread_cond_signal(&cond);
            pthread_mutex_unlock(&mutex);
            break;
        }

        // Get the next file to be processed
        file_info file = files[file_idx];
        file_idx++;

        // Release the mutex lock
        pthread_mutex_unlock(&mutex);

        // Open the file for reading
        FILE *fp = fopen(file.filename, "r");
        if (fp == NULL) {
            perror("fopen");
            exit(EXIT_FAILURE);
        }

        // Create a backup file
        char backup_filename[100];
        sprintf(backup_filename, "%s.bak", file.filename);
        FILE *fp_bak = fopen(backup_filename, "w");
        if (fp_bak == NULL) {
            perror("fopen");
            exit(EXIT_FAILURE);
        }

        // Copy the contents of the file to the backup file
        char buffer[1024];
        size_t bytes_read;
        while ((bytes_read = fread(buffer, 1, 1024, fp)) > 0) {
            fwrite(buffer, 1, bytes_read, fp_bak);
        }

        // Close the files
        fclose(fp);
        fclose(fp_bak);
    }

    return NULL;
}

int main() {
    // Initialize the file information array
    for (int i = 0; i < 100; i++) {
        files[i].filename = malloc(100);
        sprintf(files[i].filename, "file%d.txt", i);
        files[i].filesize = rand() % 10000;
    }

    // Create the thread pool
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, backup_file, NULL);
    }

    // Wait for the threads to finish processing all the files
    pthread_mutex_lock(&mutex);
    while (file_idx < 100) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Free the memory allocated for the file information array
    for (int i = 0; i < 100; i++) {
        free(files[i].filename);
    }

    return EXIT_SUCCESS;
}