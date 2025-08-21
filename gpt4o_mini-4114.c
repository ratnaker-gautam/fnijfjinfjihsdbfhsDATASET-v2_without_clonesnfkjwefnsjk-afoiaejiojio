//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>
#include <string.h>

#define URL "http://example.com"
#define LOG_FILE "uptime_log.txt"
#define CHECK_INTERVAL 10 // seconds

void log_status(const char *url, const char *status) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }
    
    time_t current_time;
    time(&current_time);
    fprintf(log_file, "%s - %s : %s\n", ctime(&current_time), url, status);
    
    fclose(log_file);
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    int success = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Only check response headers

        res = curl_easy_perform(curl);
        
        if (res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if (response_code == 200) {
                success = 1; // Website is up
            }
        } else {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        
        curl_easy_cleanup(curl);
    }
    
    curl_global_cleanup();
    return success;
}

void monitor_website(const char *url) {
    while (1) {
        int result = check_website(url);
        if (result) {
            log_status(url, "UP");
        } else {
            log_status(url, "DOWN");
        }
        sleep(CHECK_INTERVAL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *url = argv[1];
    
    printf("Starting uptime monitor for %s...\n", url);
    monitor_website(url);
    
    return EXIT_SUCCESS;
}