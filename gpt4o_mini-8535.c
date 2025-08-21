//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_URLS 100
#define THREAD_POOL_SIZE 4

typedef struct {
    char *url;
    char *sanitized_url;
} UrlTask;

void *sanitize_url(void *arg) {
    UrlTask *task = (UrlTask *)arg;
    char *url = task->url;
    char *sanitized = malloc(MAX_URL_LENGTH);
    int j = 0;

    for (int i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        char c = url[i];
        // Allow only certain characters in sanitized URL
        if (isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~' || c == ':' || c == '/' || c == '?' || c == '=' || c == '&') {
            sanitized[j++] = c;
        }
    }
    sanitized[j] = '\0'; // Null terminate the string
    task->sanitized_url = sanitized;
    return NULL;
}

void read_urls(const char *filename, char urls[MAX_URLS][MAX_URL_LENGTH], int *url_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    *url_count = 0;
    while (fgets(urls[*url_count], MAX_URL_LENGTH, file) && *url_count < MAX_URLS) {
        urls[*url_count][strcspn(urls[*url_count], "\n")] = 0; // Remove newline
        (*url_count)++;
    }
    fclose(file);
}

void write_sanitized_urls(const char *filename, char sanitized_urls[MAX_URLS][MAX_URL_LENGTH], int url_count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < url_count; i++) {
        fprintf(file, "%s\n", sanitized_urls[i]);
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char urls[MAX_URLS][MAX_URL_LENGTH];
    char sanitized_urls[MAX_URLS][MAX_URL_LENGTH];
    int url_count = 0;

    read_urls(argv[1], urls, &url_count);

    pthread_t threads[THREAD_POOL_SIZE];
    UrlTask tasks[THREAD_POOL_SIZE];
    
    for (int i = 0; i < url_count; i++) {
        tasks[i % THREAD_POOL_SIZE].url = urls[i];

        if (i % THREAD_POOL_SIZE == THREAD_POOL_SIZE - 1 || i == url_count - 1) {
            for (int j = 0; j < THREAD_POOL_SIZE && j <= i; j++) {
                pthread_create(&threads[j], NULL, sanitize_url, (void *)&tasks[j]);
            }
            for (int j = 0; j < THREAD_POOL_SIZE && j <= i; j++) {
                pthread_join(threads[j], NULL);
                strncpy(sanitized_urls[i - (i % THREAD_POOL_SIZE) + j], tasks[j].sanitized_url, MAX_URL_LENGTH);
                free(tasks[j].sanitized_url); // Free allocated memory
            }
        }
    }

    write_sanitized_urls(argv[2], sanitized_urls, url_count);

    printf("Sanitization completed. Sanitized URLs written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}