//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define URL "http://yourwebsite.com"
#define TIMEOUT 10
#define CHECK_INTERVAL 60
#define MAX_ATTEMPTS 5

typedef struct {
    int success_count;
    int failure_count;
} Status;

void log_status(const char *msg) {
    FILE *logfile;
    logfile = fopen("uptime_log.txt", "a");
    if (logfile) {
        time_t now = time(NULL);
        fprintf(logfile, "[%s] %s\n", ctime(&now), msg);
        fclose(logfile);
    } else {
        fprintf(stderr, "Could not open log file for writing.\n");
    }
}

Status check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    Status status = {0, 0};
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        
        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
            status.failure_count++;
            log_status("Website is down.");
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if (response_code == 200) {
                status.success_count++;
                log_status("Website is up.");
            } else {
                status.failure_count++;
                log_status("Website returned an error code.");
            }
        }
        
        curl_easy_cleanup(curl);
    }
    
    curl_global_cleanup();
    return status;
}

void monitor_website() {
    Status overall_status = {0, 0};
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        Status current_status = check_url(URL);
        overall_status.success_count += current_status.success_count;
        overall_status.failure_count += current_status.failure_count;
        
        printf("Attempt %d: Successes: %d, Failures: %d\n", 
               attempts + 1, current_status.success_count, current_status.failure_count);
               
        attempts++;
        sleep(CHECK_INTERVAL);
    }
    
    printf("Monitoring complete. Total successes: %d, Total failures: %d\n", 
           overall_status.success_count, overall_status.failure_count);
}

int main() {
    printf("Uptime Monitor Initiated...\n");
    monitor_website();
    return 0;
}