//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define CHECK_INTERVAL 5 // seconds
#define TIMEOUT 10 // seconds

void check_url(const char *url) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        // Set the URL to check
        curl_easy_setopt(curl, CURLOPT_URL, url);
        // Set the timeout for the request
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        
        // Follow redirects, if any
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

        // Make the request
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            printf("Error accessing %s: %s\n", url, curl_easy_strerror(res));
        } else {
            long http_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            if (http_code == 200) {
                printf("Website %s is UP (HTTP Status: %ld)\n", url, http_code);
            } else {
                printf("Website %s is DOWN (HTTP Status: %ld)\n", url, http_code);
            }
        }

        // Cleanup
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

int main() {
    const char *urls[MAX_URLS] = {
        "https://www.google.com",
        "https://www.github.com",
        "https://www.example.com",
        "https://www.nonexistentwebsite.xyz",
        "https://www.wikipedia.org",
        "https://www.stackoverflow.com",
        "https://api.github.com",
        "https://www.reddit.com",
        "https://www.pythontutor.com",
        "https://www.invalid-url.nonexistent"
    };

    // Track the start time for uptime logging
    time_t start_time, current_time;
    double elapsed_time;

    start_time = time(NULL);

    while (1) {
        printf("Checking website statuses:\n");
        
        for (int i = 0; i < MAX_URLS; i++) {
            check_url(urls[i]);
        }

        // Log elapsed time since start for monitoring purposes
        current_time = time(NULL);
        elapsed_time = difftime(current_time, start_time);
        printf("Checked all URLs. Time elapsed: %.0f seconds.\n\n", elapsed_time);

        // Wait for the defined interval before the next check
        sleep(CHECK_INTERVAL);
    }

    return 0;
}