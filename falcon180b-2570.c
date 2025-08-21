//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

// Callback function for writing response data to a buffer
size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    char *buffer = (char *)ptr;
    size_t buffer_size = size * nmemb;
    printf("%.*s", (int)buffer_size, buffer);
    return buffer_size;
}

// Function to make HTTP request asynchronously
void *make_request(void *arg) {
    struct curl_slist *headers = NULL;
    CURL *curl;
    CURLcode res;

    char *url = (char *)arg;

    // Initialize cURL
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    // Set URL to request
    curl_easy_setopt(curl, CURLOPT_URL, url);

    // Set custom headers
    headers = curl_slist_append(headers, "Accept: application/json");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    // Set callback function for writing response data
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);

    // Perform request
    res = curl_easy_perform(curl);

    // Check for errors
    if(res!= CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                curl_easy_strerror(res));
    }

    // Clean up cURL
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);

    return NULL;
}

int main() {
    pthread_t thread_id;
    int num_threads = 5;
    char *urls[] = {
        "https://jsonplaceholder.typicode.com/posts/1",
        "https://jsonplaceholder.typicode.com/posts/2",
        "https://jsonplaceholder.typicode.com/posts/3",
        "https://jsonplaceholder.typicode.com/posts/4",
        "https://jsonplaceholder.typicode.com/posts/5"
    };

    // Create threads for each URL
    for(int i = 0; i < num_threads; i++) {
        pthread_create(&thread_id, NULL, make_request, urls[i]);
    }

    // Wait for all threads to finish
    for(int i = 0; i < num_threads; i++) {
        pthread_join(thread_id, NULL);
    }

    return 0;
}