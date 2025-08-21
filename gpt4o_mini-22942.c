//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define URL "http://example.com"
#define LOGFILE "uptime_log.txt"
#define CHECK_INTERVAL 10  // in seconds

// Function to log uptime results to a file
void log_result(const char *url, int response_code, const char *timestamp) {
    FILE *log_file = fopen(LOGFILE, "a");
    if (!log_file) {
        fprintf(stderr, "Could not open log file for writing.\n");
        return;
    }
    fprintf(log_file, "URL: %s, Response Code: %d, Timestamp: %s\n", url, response_code, timestamp);
    fclose(log_file);
}

// Function to perform the URL check
int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    int response_code = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        // Follow redirections
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Don't need the body, just the response code

        // Perform the request
        res = curl_easy_perform(curl);
        // Check for errors
        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        } else {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Clean up
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return response_code;
}

// Function to get current timestamp as a string
void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

int main() {
    char timestamp[20];
    int response_code;

    printf("Starting website uptime monitor for %s, logging to %s...\n", URL, LOGFILE);

    // Infinite loop to keep checking the website
    while (1) {
        response_code = check_website(URL);
        get_timestamp(timestamp, sizeof(timestamp));

        if (response_code >= 200 && response_code < 400) {
            printf("[%s] %s is UP! (Response Code: %d)\n", timestamp, URL, response_code);
        } else {
            printf("[%s] %s is DOWN! (Response Code: %d)\n", timestamp, URL, response_code);
        }

        // Log the result
        log_result(URL, response_code, timestamp);

        // Wait before the next check
        sleep(CHECK_INTERVAL);
    }

    return 0;
}