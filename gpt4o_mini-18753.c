//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define TIME_INTERVAL 10
#define BUFFER_SIZE 1024

// Function to check the status of a URL
int check_url_status(const char *url) {
    CURL *curl;
    CURLcode res;
    long http_code = 0;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L); // Timeout in 5 seconds

        // Perform the request
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1;
        }
        
        // Get the HTTP response code
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Could not initialize curl\n");
        return -1;
    }

    return (int)http_code;
}

// Function to log the status of a URL
void log_status(const char *url, int http_code) {
    FILE *log_file = fopen("uptime_log.txt", "a");
    if(log_file == NULL) {
        fprintf(stderr, "Could not open log file\n");
        return;
    }
    if(http_code >= 200 && http_code < 400) {
        fprintf(log_file, "✅ %s is UP! (HTTP Code: %d)\n", url, http_code);
    } else {
        fprintf(log_file, "❌ %s is DOWN! (HTTP Code: %d)\n", url, http_code);
    }
    fclose(log_file);
}

int main() {
    char *urls[MAX_URLS] = {
        "https://www.google.com",
        "https://www.github.com",
        "https://invalid.url.test", // This one is likely to fail
        "https://www.openai.com",
        // Add more URLs as needed, just to fill up to MAX_URLS
    };
    int total_urls = 4; // We have added 4 URLs

    printf("😮 Welcome to the Ultimate Website Uptime Monitor! 😮\n");
    printf("🚀 Monitoring %d URLs every %d seconds...\n\n", total_urls, TIME_INTERVAL);

    while(1) {
        for(int i = 0; i < total_urls; i++) {
            printf("🕵️ Checking URL: %s...\n", urls[i]);
            int status_code = check_url_status(urls[i]);

            if(status_code != -1) {
                log_status(urls[i], status_code);
            } else {
                printf("🔴 Oops! Unable to check the URL: %s\n", urls[i]);
            }
            sleep(1); // Sleep for a second between checks to avoid being too aggressive
        }
        
        printf("\n😴 Waiting for %d seconds before next check...\n\n", TIME_INTERVAL);
        sleep(TIME_INTERVAL);
    }

    return 0; // This code will never reach here due to the infinite loop
}