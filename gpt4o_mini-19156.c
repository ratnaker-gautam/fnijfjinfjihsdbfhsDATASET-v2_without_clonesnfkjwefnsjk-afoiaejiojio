//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <curl/curl.h>

#define MAX_URLS 10
#define MAX_URL_LENGTH 256
#define TIME_INTERVAL 60

typedef struct {
    char urls[MAX_URLS][MAX_URL_LENGTH];
    int url_count;
} UptimeMonitor;

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb;  // Ignore the response data
}

int check_url(UptimeMonitor *monitor, const char *url) {
    CURL *curl;
    CURLcode res;
    int status_code = 0;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        
        res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);
        } else {
            printf("Failed to connect to %s\n", url);
        }
        curl_easy_cleanup(curl);
    }
    return status_code;
}

void log_status(const char *url, int status_code) {
    FILE *logfile = fopen("uptime_log.txt", "a");
    if (logfile) {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        fprintf(logfile, "[%ld.%06ld] URL: %s Status Code: %d\n", tv.tv_sec, tv.tv_usec, url, status_code);
        fclose(logfile);
    } else {
        perror("Error opening log file");
    }
}

void monitor_urls(UptimeMonitor *monitor) {
    while (1) {
        for (int i = 0; i < monitor->url_count; i++) {
            int status_code = check_url(monitor, monitor->urls[i]);
            log_status(monitor->urls[i], status_code);
        }
        sleep(TIME_INTERVAL);
    }
}

int main() {
    UptimeMonitor monitor;
    monitor.url_count = 0;

    printf("Enter up to %d URLs (type 'done' to finish):\n", MAX_URLS);
    while (monitor.url_count < MAX_URLS) {
        printf("URL %d: ", monitor.url_count + 1);
        char input[MAX_URL_LENGTH];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Strip newline

        if (strcmp(input, "done") == 0) {
            break;
        }

        strncpy(monitor.urls[monitor.url_count], input, MAX_URL_LENGTH);
        monitor.url_count++;
    }

    printf("Starting uptime monitor for %d URLs...\n", monitor.url_count);
    monitor_urls(&monitor);

    return 0;
}