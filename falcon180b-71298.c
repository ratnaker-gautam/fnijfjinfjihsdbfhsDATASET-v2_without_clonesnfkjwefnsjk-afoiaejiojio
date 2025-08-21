//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_URLS 100
#define MAX_URL_LEN 512

typedef struct {
    char url[MAX_URL_LEN];
    char sanitized_url[MAX_URL_LEN];
    int sanitized;
} url_data;

void *sanitize_url(void *arg) {
    url_data *data = (url_data *) arg;

    if (data->sanitized) {
        return NULL;
    }

    char *ptr = data->url;
    char *sanitized_ptr = data->sanitized_url;

    // Sanitize the URL by removing any non-alphanumeric characters
    while (*ptr) {
        if (isalnum(*ptr)) {
            *sanitized_ptr++ = *ptr;
        }
        ptr++;
    }

    // Add null terminator to sanitized URL
    sanitized_ptr[0] = '\0';

    data->sanitized = 1;

    return NULL;
}

int main() {
    pthread_t threads[MAX_URLS];
    url_data urls[MAX_URLS];

    int num_urls = 0;

    // Add URLs to be sanitized
    strcpy(urls[num_urls].url, "https://www.example.com/path/to/page?query=string&param=value#fragment");
    urls[num_urls].sanitized = 0;
    num_urls++;

    strcpy(urls[num_urls].url, "http://www.example.com/path/to/page?query=string&param=value#fragment");
    urls[num_urls].sanitized = 0;
    num_urls++;

    // Create threads to sanitize each URL
    for (int i = 0; i < num_urls; i++) {
        pthread_create(&threads[i], NULL, sanitize_url, &urls[i]);
    }

    // Join threads
    for (int i = 0; i < num_urls; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print sanitized URLs
    for (int i = 0; i < num_urls; i++) {
        printf("Sanitized URL: %s\n", urls[i].sanitized_url);
    }

    return 0;
}