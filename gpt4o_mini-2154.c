//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define URL "http://example.com"
#define CHECK_INTERVAL 10 // seconds
#define LOG_FILE "uptime_log.txt"

// Function to log uptime status
void log_uptime_status(const char *url, int status) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        time_t now;
        time(&now);
        fprintf(file, "%s - %s: %s\n", ctime(&now), url, status == 200 ? "UP" : "DOWN");
        fclose(file);
    } else {
        perror("Failed to open log file");
    }
}

// Function to perform the URL check
int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        res = curl_easy_perform(curl);

        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return response_code;
        } else {
            fprintf(stderr, "Curl error: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return -1; // Error occurred
        }
    }
    curl_global_cleanup();
    return -1; // Error occurred
}

// Main function for uptime monitoring
int main() {
    int status;
    
    printf("Starting Uptime Monitor for %s...\n", URL);

    while (1) {
        status = check_url(URL);
        
        if (status == 200) {
            printf("%s is UP\n", URL);
        } else {
            printf("%s is DOWN (Status: %d)\n", URL, status);
        }

        log_uptime_status(URL, status);
        sleep(CHECK_INTERVAL); // Wait for the next check
    }

    return 0;
}