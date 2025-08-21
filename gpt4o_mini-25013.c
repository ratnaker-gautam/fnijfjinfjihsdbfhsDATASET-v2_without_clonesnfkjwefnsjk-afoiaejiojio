//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 100
#define MAX_URL_LENGTH 2083
#define LOG_FILE "uptime_log.txt"
#define CHECK_INTERVAL 10 // in seconds

typedef struct {
    char url[MAX_URL_LENGTH];
    int status_code;
} Monitor;

void log_status(Monitor *monitor, int count) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char time_buffer[26];
    strftime(time_buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s - URL: %s Status Code: %d\n", time_buffer, monitor[i].url, monitor[i].status_code);
    }

    fclose(file);
}

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    return size * nmemb; // We don't need the response body for this example
}

void check_urls(Monitor *monitor, int count) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        for (int i = 0; i < count; i++) {
            curl_easy_setopt(curl, CURLOPT_URL, monitor[i].url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

            // Follow redirections
            curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
            
            // Perform the request
            res = curl_easy_perform(curl);
            if (res != CURLE_OK) {
                fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
                monitor[i].status_code = -1; // Indicates an error
            } else {
                // Get the response code
                long response_code;
                curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
                monitor[i].status_code = (int)response_code;
            }
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

int main() {
    Monitor monitors[MAX_URLS];
    int url_count = 0;

    // Example URLs to monitor
    const char *urls[] = {
        "http://example.com",
        "http://example.org",
        "http://example.net",
        "http://nonexistent.url"
    };

    // Populate monitors
    for (int i = 0; i < sizeof(urls) / sizeof(urls[0]) && url_count < MAX_URLS; i++) {
        strncpy(monitors[url_count].url, urls[i], MAX_URL_LENGTH);
        monitors[url_count].status_code = 0;
        url_count++;
    }

    printf("Starting URL uptime monitor for %d URLs...\n", url_count);
    
    while (1) {
        check_urls(monitors, url_count);
        log_status(monitors, url_count);
        sleep(CHECK_INTERVAL);
    }

    return 0;
}