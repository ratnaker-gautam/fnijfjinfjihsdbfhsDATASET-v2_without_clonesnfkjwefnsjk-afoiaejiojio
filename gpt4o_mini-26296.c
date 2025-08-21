//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define MESSAGE_COUNT 5
#define THREAD_COUNT 3

int pipefd[2]; // Pipe file descriptors
pthread_mutex_t mutex;

void* writer_thread(void* arg) {
    int thread_id = *((int*)arg);
    char message[BUFFER_SIZE];

    for (int i = 0; i < MESSAGE_COUNT; i++) {
        snprintf(message, BUFFER_SIZE, "Message %d from Thread %d\n", i + 1, thread_id);

        // Lock the mutex before writing to the pipe
        pthread_mutex_lock(&mutex);
        if (write(pipefd[1], message, strlen(message)) == -1) {
            perror("Write to pipe failed");
            pthread_mutex_unlock(&mutex);
            pthread_exit(NULL);
        }
        pthread_mutex_unlock(&mutex);
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[THREAD_COUNT];
    int thread_ids[THREAD_COUNT];
    
    // Create a pipe
    if (pipe(pipefd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        perror("Mutex initialization failed");
        exit(EXIT_FAILURE);
    }

    // Create writer threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, writer_thread, &thread_ids[i]) != 0) {
            perror("Thread creation failed");
            exit(EXIT_FAILURE);
        }
    }

    // Close the write end of the pipe in the main thread
    close(pipefd[1]);

    // Read messages from the pipe
    char buffer[BUFFER_SIZE];
    int bytes_read;

    printf("Main thread reading messages:\n");
    while ((bytes_read = read(pipefd[0], buffer, BUFFER_SIZE)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("%s", buffer);
    }

    // Close the read end of the pipe
    close(pipefd[0]);

    // Join writer threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}