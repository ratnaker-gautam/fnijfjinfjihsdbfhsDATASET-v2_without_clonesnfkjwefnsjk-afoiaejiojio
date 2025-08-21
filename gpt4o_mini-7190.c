//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>
#include <unistd.h>

#define TIMEOUT 5 // Timeout in seconds
#define MAX_URLS 10

typedef struct {
    char url[256];
    int is_up;
} Monitor;

// Function to check if a URL is up
void* check_url(void* arg) {
    Monitor* monitor = (Monitor*)arg;
    CURL* curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, monitor->url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want the HTTP response code
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            long http_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            monitor->is_up = (http_code >= 200 && http_code < 400) ? 1 : 0;
            printf("Checked %s: HTTP status %ld - %s\n", monitor->url, http_code, monitor->is_up ? "UP" : "DOWN");
        } else {
            monitor->is_up = 0;
            printf("Failed to connect to %s: %s\n", monitor->url, curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }
    return NULL;
}

// Function to display the status
void display_status(Monitor monitors[], int count) {
    printf("-----------------------------\n");
    printf("URL Status Monitor Report:\n");
    printf("-----------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s - %s\n", monitors[i].url, monitors[i].is_up ? "UP" : "DOWN");
    }
    printf("-----------------------------\n");
}

// Main function
int main() {
    pthread_t threads[MAX_URLS];
    Monitor monitors[MAX_URLS];
    int url_count = 0;

    // Sample URLs to monitor
    strcpy(monitors[url_count++].url, "https://www.google.com");
    strcpy(monitors[url_count++].url, "https://www.github.com");
    strcpy(monitors[url_count++].url, "https://www.nonexistentwebsite123456.com");
    strcpy(monitors[url_count++].url, "https://www.wikipedia.org");
    strcpy(monitors[url_count++].url, "https://www.python.org");

    // Monitor each URL in a separate thread
    for (int i = 0; i < url_count; i++) {
        monitors[i].is_up = 0;  // Initialize as DOWN
        if (pthread_create(&threads[i], NULL, check_url, (void*)&monitors[i]) != 0) {
            fprintf(stderr, "Error creating thread for %s\n", monitors[i].url);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < url_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display the results
    display_status(monitors, url_count);

    return EXIT_SUCCESS;
}