//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

#define NUM_THREADS 5
#define URL_COUNT 5

const char* urls[URL_COUNT] = {
    "http://example.com",
    "http://example.org",
    "http://example.net",
    "http://example.edu",
    "http://example.io"
};

typedef struct {
    const char* url;
    char* title;
} UrlData;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t total_size = size * nmemb;
    UrlData* data = (UrlData*)userp;

    // Find title within the HTML
    const char* start = strstr(contents, "<title>");
    const char* end = strstr(contents, "</title>");

    if (start && end) {
        start += 7; // Move pointer to the end of <title>
        size_t length = end - start;
        if (length > 0) {
            data->title = malloc(length + 1);
            strncpy(data->title, start, length);
            data->title[length] = '\0'; // Null-terminate the string
        }
    }

    return total_size;
}

void* fetch_title(void* arg) {
    UrlData* data = (UrlData*)arg;
    CURL* curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, data->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, data);
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        curl_easy_cleanup(curl);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    UrlData url_data[NUM_THREADS];

    // Initialize curl library
    curl_global_init(CURL_GLOBAL_DEFAULT);

    for(int i = 0; i < NUM_THREADS; i++) {
        url_data[i].url = urls[i % URL_COUNT];
        url_data[i].title = NULL;

        if (pthread_create(&threads[i], NULL, fetch_title, (void*)&url_data[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return EXIT_FAILURE;
        }
    }

    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        if (url_data[i].title) {
            printf("URL: %s\nTitle: %s\n\n", url_data[i].url, url_data[i].title);
            free(url_data[i].title); // Free the allocated title string
        } else {
            printf("URL: %s\nTitle: Not found\n\n", url_data[i].url);
        }
    }

    // Cleanup curl library
    curl_global_cleanup();

    return EXIT_SUCCESS;
}