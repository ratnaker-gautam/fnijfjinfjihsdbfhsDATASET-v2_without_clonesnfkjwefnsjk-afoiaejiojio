//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define URL "http://example.com"  // Change this URL to the website you want to monitor
#define MAX_LOG_SIZE 1024
#define CHECK_INTERVAL 60  // Interval in seconds

void log_result(const char *url, int status_code, const char *timestamp) {
    FILE *logfile = fopen("uptime_monitor.log", "a");
    if (logfile == NULL) {
        perror("Could not open log file");
        return;
    }
    fprintf(logfile, "Timestamp: %s | URL: %s | Status Code: %d\n", timestamp, url, status_code);
    fclose(logfile);
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;
    
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body, just the header

        res = curl_easy_perform(curl);
        
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return -1;
        }

        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        
        return (int)response_code;
    }

    fprintf(stderr, "Could not initialize curl\n");
    return -1;
}

void get_current_time(char *buffer, size_t buffer_size) {
    time_t rawtime;
    struct tm *timeinfo;
    
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, buffer_size, "%Y-%m-%d %H:%M:%S", timeinfo);
}

int main(int argc, char **argv) {
    char timestamp[20];
    int status_code;

    printf("Starting uptime monitor for %s...\n", URL);
    
    while (1) {
        status_code = check_website(URL);
        
        get_current_time(timestamp, sizeof(timestamp));
        
        if (status_code >= 200 && status_code < 400) {
            printf("[%s] Website is UP (Status Code: %d)\n", timestamp, status_code);
            log_result(URL, status_code, timestamp);
        } else {
            printf("[%s] Website is DOWN (Status Code: %d)\n", timestamp, status_code);
            log_result(URL, status_code, timestamp);
        }

        sleep(CHECK_INTERVAL);
    }

    return 0;
}