//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define URL "https://example.com"
#define INTERVAL 60

int main()
{
    CURL *curl;
    CURLcode res;

    // Initialize cURL
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error initializing cURL\n");
        return EXIT_FAILURE;
    }

    // Set cURL options
    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);
    curl_easy_setopt(curl, CURLOPT_HEADER, 0L);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

    // Main loop
    while (1) {
        // Perform cURL request
        res = curl_easy_perform(curl);

        // Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "Error performing cURL request: %s\n", curl_easy_strerror(res));
            return EXIT_FAILURE;
        }

        // Get response code
        long response_code;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

        // Check if website is up
        if (response_code == 200) {
            printf("Website is up!\n");
        } else {
            printf("Website is down!\n");
        }

        // Sleep for INTERVAL seconds
        sleep(INTERVAL);
    }

    // Cleanup cURL
    curl_easy_cleanup(curl);

    return EXIT_SUCCESS;
}