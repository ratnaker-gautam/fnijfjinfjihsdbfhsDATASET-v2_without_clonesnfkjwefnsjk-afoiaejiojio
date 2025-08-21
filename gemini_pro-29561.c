//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: asynchronous
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_URLS 10
#define MAX_RETRIES 5

// URL list and associated data
struct url_info {
    char* url;
    int retries;
    bool is_up;
};

// List of URLs to monitor
struct url_info urls[MAX_URLS] = {
    { "https://google.com", 0, false },
    { "https://example.com", 0, false },
    { "https://github.com", 0, false },
    { "https://stackoverflow.com", 0, false },
    { "https://reddit.com", 0, false }
};

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to check the status of a URL
void* check_url(void* arg) {
    struct url_info* info = (struct url_info*)arg;

    CURL* curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, info->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

        CURLcode res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            // URL is up
            pthread_mutex_lock(&mutex);
            info->is_up = true;
            pthread_mutex_unlock(&mutex);
            printf("%s is up\n", info->url);
        } else {
            // URL is down
            pthread_mutex_lock(&mutex);
            info->retries++;
            pthread_mutex_unlock(&mutex);
            printf("%s is down (retry %d)\n", info->url, info->retries);
        }

        curl_easy_cleanup(curl);
    }

    return NULL;
}

// Main program
int main() {
    // Initialize libcurl
    curl_global_init(CURL_GLOBAL_ALL);

    // Create threads to check each URL
    pthread_t threads[MAX_URLS];
    for (int i = 0; i < MAX_URLS; i++) {
        pthread_create(&threads[i], NULL, check_url, &urls[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_URLS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print final status of each URL
    for (int i = 0; i < MAX_URLS; i++) {
        if (urls[i].is_up) {
            printf("%s is up\n", urls[i].url);
        } else {
            printf("%s is down (retries exhausted)\n", urls[i].url);
        }
    }

    // Cleanup libcurl
    curl_global_cleanup();

    return 0;
}