//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define URL "http://example.com"  // Change this to the website you want to monitor
#define LOGFILE "uptime_log.txt"
#define CHECK_INTERVAL 5  // Check every 5 seconds

void log_status(const char *status) {
    FILE *log_file = fopen(LOGFILE, "a");
    if (log_file != NULL) {
        time_t now;
        time(&now);
        fprintf(log_file, "[%s] %s: %s\n", ctime(&now), URL, status);
        fclose(log_file);
    } else {
        perror("Failed to open log file");
    }
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);  // We don't need the body, just check if it's reachable
        res = curl_easy_perform(curl);
        
        long response_code;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        
        return (response_code == 200) ? 1 : 0;  // 1 for up, 0 for down
    }
    return 0;  // If curl_init fails, consider it down
}

int main() {
    printf("Starting Uptime Monitor for %s...\n", URL);
    log_status("Uptime Monitor Started");

    while (1) {
        int status = check_website(URL);
        if (status) {
            printf("Status: UP\n");
            log_status("Status: UP");
        } else {
            printf("Status: DOWN\n");
            log_status("Status: DOWN");
        }
        sleep(CHECK_INTERVAL);  // Wait for the specified interval
    }
    
    return 0;  // This would never be reached due to the infinite loop
}