//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define URL_COUNT 5
#define MAX_URL_LENGTH 1024

// The maximum number of characters allowed in a sanitized URL
#define MAX_SANITIZED_LENGTH 1024

char *urls[URL_COUNT] = {
    "http://example.com/path/to resource?query=value&another=value",
    "https://secure-site.com/index.html?user=admin&password=topsecret",
    "ftp://uploads.com/files/some file name.txt",
    "invalid_url<>?query=value#section",
    "https://valid-url.com/path?with=spaces%20and@special#chars!"
};

typedef struct {
    char *url;
    char sanitized[MAX_SANITIZED_LENGTH];
} UrlTask;

void *sanitize_url(void *arg) {
    UrlTask *task = (UrlTask *)arg;
    char *url = task->url;
    int length = strlen(url);
    int j = 0;

    // Process each character in the URL
    for (int i = 0; i < length && j < MAX_SANITIZED_LENGTH - 1; i++) {
        char c = url[i];
        // Only allow alphanumeric and certain special characters
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~'
            || c == ':' || c == '/' || c == '?' || c == '&' || c == '='
            || c == '#' || c == '%' || c == '+' || c == '@' ) {
            task->sanitized[j++] = c;
        }
    }
    task->sanitized[j] = '\0'; // Null-terminate the sanitized URL
    return NULL;
}

int main() {
    pthread_t threads[URL_COUNT];
    UrlTask tasks[URL_COUNT];

    // Create threads to sanitize each URL
    for (int i = 0; i < URL_COUNT; i++) {
        tasks[i].url = urls[i];
        if (pthread_create(&threads[i], NULL, sanitize_url, &tasks[i]) != 0) {
            fprintf(stderr, "Error creating thread for URL: %s\n", urls[i]);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < URL_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print sanitized URLs
    printf("Sanitized URLs:\n");
    for (int i = 0; i < URL_COUNT; i++) {
        printf("Original: %s\n", tasks[i].url);
        printf("Sanitized: %s\n\n", tasks[i].sanitized);
    }

    return 0;
}