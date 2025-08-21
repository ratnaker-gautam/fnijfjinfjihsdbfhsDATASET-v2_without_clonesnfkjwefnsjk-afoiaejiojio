//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define TIME_INTERVAL 5  // seconds

void check_url(const char* url) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_ALL);  // Initialize libcurl
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        
        // Set options to follow redirections 
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        
        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "Error: %s for %s\n", curl_easy_strerror(res), url);
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if (response_code == 200) {
                printf("SURPRISE! %s is UP! (HTTP Code: %ld)\n", url, response_code);
            } else {
                printf("ALERT! %s is DOWN! (HTTP Code: %ld)\n", url, response_code);
            }
        }   
        // Cleanup
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "ERROR: Could not initialize curl for %s\n", url);
    }
    curl_global_cleanup(); // Cleanup global curl structures
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "OH NO! Please provide at least one URL to monitor!\n");
        return 1;
    }

    // Check if number of URLs exceeds maximum allowed
    if (argc - 1 > MAX_URLS) {
        fprintf(stderr, "YIKES! You can check a maximum of %d URLs at once!\n", MAX_URLS);
        return 1;
    }

    printf("WILD RIDE AHEAD! Monitoring the following URLs:\n");
    for (int i = 1; i < argc; ++i) {
        printf("  - %s\n", argv[i]);
    }

    // Main monitoring loop
    while (1) {
        printf("\nCHECKING URL STATUS...\n");
        for (int i = 1; i < argc; ++i) {
            check_url(argv[i]);
        }
        printf("\nSleeping for %d seconds...\n", TIME_INTERVAL);
        sleep(TIME_INTERVAL);
    }

    return 0;
}