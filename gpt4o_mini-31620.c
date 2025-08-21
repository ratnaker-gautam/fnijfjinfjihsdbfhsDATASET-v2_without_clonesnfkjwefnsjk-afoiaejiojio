//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <time.h>

#define MAX_URLS 10
#define TIME_INTERVAL 60 // Check every 60 seconds
#define LOG_FILE "uptime_log.txt"

typedef struct {
    char *url;
    int status;
} Monitor;

void log_status(const char *url, int status) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        time_t now = time(NULL);
        fprintf(log_file, "[%s] URL: %s Status: %d\n", ctime(&now), url, status);
        fclose(log_file);
    }
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb; // Ignore response content
}

int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long http_code = 0;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        res = curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        curl_easy_cleanup(curl);
        return http_code;
    }
    return -1; // Error occurred
}

void *monitor_urls(Monitor *monitors, int count) {
    while (1) {
        for (int i = 0; i < count; i++) {
            monitors[i].status = check_url(monitors[i].url);
            log_status(monitors[i].url, monitors[i].status);
        }
        sleep(TIME_INTERVAL);
    }
}

int main() {
    Monitor monitors[MAX_URLS];
    int url_count = 0;

    // Add URLs to monitor
    monitors[url_count++].url = "http://example.com";
    monitors[url_count++].url = "http://invalidurl.test"; // Intentionally wrong
    monitors[url_count++].url = "http://google.com";

    // Start monitoring
    printf("Beginning Uptime Monitoring... Press Ctrl+C to halt.\n");
    monitor_urls(monitors, url_count);
    
    return 0;
}