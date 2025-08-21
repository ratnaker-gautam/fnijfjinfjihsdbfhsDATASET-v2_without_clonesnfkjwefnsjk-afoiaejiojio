//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <time.h>

#define URL "http://example.com"    // URL to monitor
#define INTERVAL 10                  // Time interval between checks in seconds
#define LOG_FILE "uptime_log.txt"   // Log file name

void log_status(const char *status) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }
    
    time_t now;
    time(&now);
    fprintf(log_file, "[%s] %s: %s\n", ctime(&now), URL, status);
    fclose(log_file);
}

int check_website() {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Could not initialize curl\n");
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body, just the status
    res = curl_easy_perform(curl);
    
    if (res != CURLE_OK) {
        fprintf(stderr, "Curl error: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return -1;
    }

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
    curl_easy_cleanup(curl);

    return response_code == 200; // Return true if response code is 200 (OK)
}

int main() {
    printf("Website Uptime Monitor for %s\n", URL);
    printf("Logging to %s every %d seconds...\n", LOG_FILE, INTERVAL);

    while (1) {
        int result = check_website();

        if (result > 0) {
            printf("Status: UP\n");
            log_status("UP");
        } else {
            printf("Status: DOWN\n");
            log_status("DOWN");
        }

        sleep(INTERVAL);
    }

    return 0;
}