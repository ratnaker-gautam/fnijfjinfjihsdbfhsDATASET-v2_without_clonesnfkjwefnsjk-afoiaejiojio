//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 256
#define MAX_URL_LENGTH 2048

typedef struct {
    char original_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];
} Url;

sem_t semaphore;

void *sanitize_url(void *arg) {
    Url *url_data = (Url *)arg;
    char *src = url_data->original_url;
    char *dst = url_data->sanitized_url;
    size_t j = 0;

    // Simple sanitation rules: Allow alphanumeric characters and some specific symbols
    for (size_t i = 0; i < strlen(src); i++) {
        if (isalnum(src[i]) || strchr("-_.~:/?#[]@!$&'()*+,; =", src[i])) {
            dst[j++] = src[i];
        }
    }
    dst[j] = '\0';  // Null-terminate the sanitized URL

    return NULL;
}

void *read_and_process_urls(void *arg) {
    char input_buffer[BUFFER_SIZE];
    Url urls[10];
    int url_count = 0;

    while (url_count < 10) {
        printf("Enter URL (or 'exit' to quit): ");
        if (fgets(input_buffer, BUFFER_SIZE, stdin)) {
            // Remove newline
            size_t length = strlen(input_buffer);
            if (length > 0 && input_buffer[length - 1] == '\n') {
                input_buffer[length - 1] = '\0';
            }

            if (strcmp(input_buffer, "exit") == 0) {
                break;
            }

            // Store entered URL
            strncpy(urls[url_count].original_url, input_buffer, MAX_URL_LENGTH);
            url_count++;

            // Create a new thread to sanitize the URL asynchronously
            sem_wait(&semaphore);  // Wait for semaphore before processing
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, sanitize_url, &urls[url_count - 1]);
            pthread_detach(thread_id);  // Detach the thread to let it run independently
        }
    }

    // Wait for all threads to finish sanitizing
    for (int i = 0; i < url_count; i++) {
        // Just a placeholder to synchronize afterwards
        pthread_join(0, NULL);
    }

    // Output the sanitized URLs
    for (int i = 0; i < url_count; i++) {
        printf("Original URL: %s\n", urls[i].original_url);
        printf("Sanitized URL: %s\n", urls[i].sanitized_url);
    }
    
    sem_post(&semaphore);  // Release semaphore after processing

    return NULL;
}

int main() {
    sem_init(&semaphore, 0, 1);

    pthread_t reader_thread;
    pthread_create(&reader_thread, NULL, read_and_process_urls, NULL);
    pthread_join(reader_thread, NULL);  // Wait for the reader thread to finish

    sem_destroy(&semaphore);  // Clean up semaphore
    return 0;
}