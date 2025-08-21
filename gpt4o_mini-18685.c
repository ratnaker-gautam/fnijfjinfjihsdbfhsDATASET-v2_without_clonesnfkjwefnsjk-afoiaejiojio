//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define URL "http://example.com"
#define LOG_FILE "uptime_log.txt"
#define SLEEP_INTERVAL 10  // Check every 10 seconds
#define MAX_ATTEMPTS 5

void log_status(const char *url, int response_code) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening log file.\n");
        return;
    }
    if (response_code == 200) {
        fprintf(log_file, "[%ld] OK: %s is UP (Response Code: %d)\n", time(NULL), url, response_code);
    } else {
        fprintf(log_file, "[%ld] FAIL: %s is DOWN (Response Code: %d)\n", time(NULL), url, response_code);
    }
    fclose(log_file);
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;
    
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L); // Timeout after 5 seconds
        res = curl_easy_perform(curl);
        
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1; // Error occurred
        }
        
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        return (int)response_code;
    }
    return -1; // Initialization failed
}

void print_header() {
    printf("\n================== Website Uptime Monitor ==================\n");
    printf("Monitoring URL: %s\n", URL);
    printf("Logging to: %s\n", LOG_FILE);
    printf("=============================================================\n");
}

int main() {
    int attempts = 0;
    int status_code;

    print_header();

    while (attempts < MAX_ATTEMPTS) {
        status_code = check_website(URL);

        if (status_code != -1) {
            log_status(URL, status_code);
            if (status_code == 200) {
                printf("Status check %d: %s is UP (Response Code: %d)\n", attempts + 1, URL, status_code);
            } else {
                printf("Status check %d: %s is DOWN (Response Code: %d)\n", attempts + 1, URL, status_code);
            }
        } else {
            fprintf(stderr, "Attempt %d: Failed to check website\n", attempts + 1);
        }
        
        attempts++;
        sleep(SLEEP_INTERVAL);
    }

    printf("Completed monitoring. Check the log file for details.\n");
    return 0;
}