//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define LOG_FILE "log.txt"
#define BUFFER_SIZE 1024

// Mutex for file access
pthread_mutex_t file_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to read log file
void *read_log_file(void *arg) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int thread_id = *(int *) arg;

    fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        printf("Thread %d: Error opening log file\n", thread_id);
        exit(1);
    }

    while (fgets(buffer, BUFFER_SIZE, fp)!= NULL) {
        printf("Thread %d: %s", thread_id, buffer);
    }

    fclose(fp);
    return NULL;
}

// Function to write log file
void *write_log_file(void *arg) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int thread_id = *(int *) arg;

    fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        printf("Thread %d: Error opening log file\n", thread_id);
        exit(1);
    }

    while (fgets(buffer, BUFFER_SIZE, stdin)!= NULL) {
        fputs(buffer, fp);
    }

    fclose(fp);
    return NULL;
}

// Function to create threads
void create_threads(void) {
    int thread_id;
    pthread_t thread_handle[MAX_THREADS];

    for (thread_id = 0; thread_id < MAX_THREADS; thread_id++) {
        pthread_create(&thread_handle[thread_id], NULL, read_log_file, (void *) &thread_id);
    }

    for (thread_id = 0; thread_id < MAX_THREADS; thread_id++) {
        pthread_create(&thread_handle[thread_id], NULL, write_log_file, (void *) &thread_id);
    }
}

// Main function
int main() {
    create_threads();

    return 0;
}