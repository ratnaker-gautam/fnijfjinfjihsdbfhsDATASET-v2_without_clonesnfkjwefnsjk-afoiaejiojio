//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define MAX_URL_LENGTH 2048
#define INTERVAL 5

// Function to check the status of a URL
int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    int status_code = 0;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Timeout after 10 seconds
        
        // Perform the request
        res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);
        } else {
            fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
        }
        curl_easy_cleanup(curl);
    }
    return status_code;
}

// Function to display the status
void display_status(const char *url, int status_code) {
    if (status_code == 200) {
        printf("URL: %s is UP (Status Code: %d)\n", url, status_code);
    } else {
        printf("URL: %s is DOWN (Status Code: %d)\n", url, status_code);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <url1> <url2> ... <urlN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *urls[MAX_URLS];
    int url_count = argc - 1;

    for (int i = 0; i < url_count; i++) {
        urls[i] = argv[i + 1];
    }

    // Initialize the libcurl
    curl_global_init(CURL_GLOBAL_DEFAULT);

    while (1) {
        printf("\nChecking website statuses...\n");
        for (int i = 0; i < url_count; i++) {
            int status_code = check_url(urls[i]);
            display_status(urls[i], status_code);
        }
        printf("Waiting for %d seconds before the next check...\n", INTERVAL);
        sleep(INTERVAL);
    }

    // Clean up the libcurl
    curl_global_cleanup();
    return EXIT_SUCCESS;
}