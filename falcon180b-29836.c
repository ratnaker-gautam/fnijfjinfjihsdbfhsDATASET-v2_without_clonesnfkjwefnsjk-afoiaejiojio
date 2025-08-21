//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_URL_LENGTH 1024
#define MAX_THREADS 10
#define THREAD_STACK_SIZE 1024*1024

typedef struct {
    char url[MAX_URL_LENGTH];
} url_t;

void *sanitize_url(void *arg) {
    url_t *url = (url_t *) arg;

    char *ptr = url->url;
    while (*ptr) {
        if (!isalnum(*ptr) && *ptr!= '.' && *ptr!= '-' && *ptr!= '_' && *ptr!= '~') {
            *ptr = '%';
        }
        ptr++;
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    url_t urls[MAX_THREADS];

    int num_urls = 0;

    printf("Enter URLs to sanitize (enter 'done' when finished):\n");
    char input[MAX_URL_LENGTH];
    while (fgets(input, MAX_URL_LENGTH, stdin)) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        if (num_urls >= MAX_THREADS) {
            printf("Error: Too many URLs entered.\n");
            break;
        }

        strcpy(urls[num_urls].url, input);
        num_urls++;
    }

    for (int i = 0; i < num_urls; i++) {
        pthread_create(&threads[i], NULL, sanitize_url, &urls[i]);
    }

    for (int i = 0; i < num_urls; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All URLs sanitized.\n");

    return 0;
}