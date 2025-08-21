//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define URL_LENGTH 256
#define LOG_FILE "uptime_log.txt"
#define CHECK_INTERVAL 60 // in seconds
#define MAX_URLS 10

typedef struct {
    char url[URL_LENGTH];
    time_t last_checked;
    int status_code;
} target_url;

void log_status(const char *url, int status_code) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(file, "[%s] URL: %s Status: %d\n", ctime(&now), url, status_code);
    fclose(file);
}

size_t read_callback(void *ptr, size_t size, size_t nmemb, void *data) {
    return size * nmemb;
}

int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, read_callback);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return -1;
        }
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL\n");
        curl_global_cleanup();
        return -1;
    }
    
    curl_global_cleanup();
    return (int)response_code;
}

void monitor_urls(target_url *urls, int number_of_urls) {
    while (1) {
        time_t current_time = time(NULL);
        
        for (int i = 0; i < number_of_urls; i++) {
            if (difftime(current_time, urls[i].last_checked) >= CHECK_INTERVAL) {
                printf("Checking URL: %s...\n", urls[i].url);
                int status = check_url(urls[i].url);
                
                if (status != -1) {
                    urls[i].status_code = status;
                    log_status(urls[i].url, status);
                    urls[i].last_checked = current_time;
                }
            }
        }
        sleep(5);
    }
}

int main() {
    target_url urls[MAX_URLS];
    int number_of_urls = 0;

    // Add URLs to monitor
    snprintf(urls[number_of_urls++].url, URL_LENGTH, "http://example.com"); // Example URL
    snprintf(urls[number_of_urls++].url, URL_LENGTH, "http://example.org"); // Another example URL
    snprintf(urls[number_of_urls++].url, URL_LENGTH, "http://google.com"); // Yet another example URL

    // Initialize last checked time and status code for each URL
    for (int i = 0; i < number_of_urls; i++) {
        urls[i].last_checked = 0; // Initial check time
        urls[i].status_code = 0; // Initial status code
    }

    // Start monitoring the URLs
    monitor_urls(urls, number_of_urls);
    
    return 0;
}