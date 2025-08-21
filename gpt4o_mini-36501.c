//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 100
#define BUFFER_SIZE 256

typedef struct {
    char urls[MAX_URLS][BUFFER_SIZE];
    int url_count;
    int check_interval;
} UptimeMonitor;

CURL *curl;
CURLcode res;

void initialize_monitor(UptimeMonitor *monitor) {
    monitor->url_count = 0;
    monitor->check_interval = 5; // Default check interval (seconds)
}

void add_url(UptimeMonitor *monitor, const char *url) {
    if (monitor->url_count < MAX_URLS) {
        snprintf(monitor->urls[monitor->url_count], BUFFER_SIZE, "%s", url);
        monitor->url_count++;
    } else {
        printf("Maximum URL limit reached. Cannot add more URLs.\n");
    }
}

void check_url(const char *url) {
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We do not need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Set a timeout for the request

        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            printf("Failed to check URL: %s, Error: %s\n", url, curl_easy_strerror(res));
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            printf("URL: %s, Response Code: %ld\n", url, response_code);
        }
        curl_easy_cleanup(curl);
    } else {
        printf("Curl initialization failed!\n");
    }
}

void run_monitor(UptimeMonitor *monitor) {
    while (1) {
        time_t now;
        time(&now);
        printf("Uptime Monitor Check at %s", ctime(&now));

        for (int i = 0; i < monitor->url_count; i++) {
            check_url(monitor->urls[i]);
        }
        printf("Waiting for %d seconds before next check...\n", monitor->check_interval);
        sleep(monitor->check_interval);
    }
}

int main(int argc, char *argv[]) {
    UptimeMonitor monitor;
    initialize_monitor(&monitor);

    // Adding URLs from command line arguments
    if (argc < 2) {
        printf("Usage: %s <url1> <url2> ... <urlN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        add_url(&monitor, argv[i]);
    }

    printf("Starting Uptime Monitor for %d URLs...\n", monitor.url_count);
    run_monitor(&monitor);

    return EXIT_SUCCESS;
}