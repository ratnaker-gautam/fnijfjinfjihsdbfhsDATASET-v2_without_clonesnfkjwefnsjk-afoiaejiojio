//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <curl/curl.h>

#define URL "http://example.com" // Replace with the URL to monitor
#define INTERVAL 60               // Check every 60 seconds

void log_status(const char *url, int response_code, const char *timestamp) {
    FILE *log_file = fopen("uptime_log.txt", "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }
    fprintf(log_file, "[%s] %s - Status Code: %d\n", timestamp, url, response_code);
    fclose(log_file);
}

void check_uptime(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only need the response code
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Set timeout to avoid long delays

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            response_code = 0; // Treat as down
        } else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        }
        
        time_t now;
        time(&now);
        char timestamp[20];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        
        log_status(url, response_code, timestamp);
        
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL\n");
    }
}

int main() {
    printf("Starting website uptime monitor for '%s'...\n", URL);
    
    while(1) {
        check_uptime(URL);
        sleep(INTERVAL);
    }
    
    return 0; // This line will never be reached
}