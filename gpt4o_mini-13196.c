//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define URL_BUFFER_SIZE 256
#define LOG_FILE "visited_urls.txt"

void log_url(const char *url) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        fprintf(file, "%s\n", url);
        fclose(file);
    } else {
        perror("Failed to open log file");
    }
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb;  // ignore the data received
}

void initialize_curl() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

void cleanup_curl() {
    curl_global_cleanup();
}

void fetch_url(const char *url) {
    CURL *curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        
        // Execute the request
        CURLcode res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            log_url(url);
        }

        // Clean up
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL\n");
    }
}

void print_help() {
    printf("URL Tracker Plugin Example\n");
    printf("Usage: url_tracker <url1> <url2> ... <urlN>\n");
    printf("Logs the URLs visited into %s\n", LOG_FILE);
}

int main(int argc, char *argv[]) {
    if(argc < 2) {
        print_help();
        return EXIT_FAILURE;
    }

    initialize_curl();

    for(int i = 1; i < argc; i++) {
        fetch_url(argv[i]);
    }

    cleanup_curl();

    printf("Finished tracking URLs.\n");

    return EXIT_SUCCESS;
}