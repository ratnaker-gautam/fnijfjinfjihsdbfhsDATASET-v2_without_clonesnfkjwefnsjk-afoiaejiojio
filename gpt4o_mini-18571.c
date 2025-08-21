//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_URLS 10
#define UPTIME_CHECK_INTERVAL 5 // seconds
#define URL_LENGTH 256

typedef struct {
    char urls[MAX_URLS][URL_LENGTH];
    int url_count;
} MonitorConfig;

void init_monitor_config(MonitorConfig *config) {
    config->url_count = 0;
}

void add_url(MonitorConfig *config, const char *url) {
    if (config->url_count < MAX_URLS) {
        strncpy(config->urls[config->url_count++], url, URL_LENGTH - 1);
        config->urls[config->url_count - 1][URL_LENGTH - 1] = '\0'; // Ensure null termination
    } else {
        printf("Maximum number of URLs reached!\n");
    }
}

size_t dummy_write(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb; // Ignore the data fetched
}

void check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, dummy_write);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only need the header

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if (response_code == 200) {
                printf("Uptime Check: %s is UP! (Response Code: %ld)\n", url, response_code);
            } else {
                printf("Uptime Check: %s is DOWN! (Response Code: %ld)\n", url, response_code);
            }
        }
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL.\n");
    }
}

void monitor(MonitorConfig *config) {
    while (1) {
        for (int i = 0; i < config->url_count; i++) {
            check_url(config->urls[i]);
        }
        sleep(UPTIME_CHECK_INTERVAL);
    }
}

int main() {
    MonitorConfig config;
    init_monitor_config(&config);

    // Example URLs
    add_url(&config, "https://www.google.com");
    add_url(&config, "https://www.example.com");
    add_url(&config, "https://www.github.com");
    add_url(&config, "https://www.nonexistentwebsite12345.com");

    printf("Website Uptime Monitor started. Monitoring %d URLs...\n", config.url_count);
    monitor(&config);

    return 0;
}