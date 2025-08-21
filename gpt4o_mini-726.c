//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define URL_COUNT 5
#define SLEEP_INTERVAL 30
#define MAX_ERROR_COUNT 3

typedef struct {
    char url[256];
    int error_count;
} Monitor;

void check_site(Monitor *monitor) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, monitor->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want to check connectivity
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Timeout after 10 seconds

        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            printf("ERROR: Could not reach %s. %s\n", monitor->url, curl_easy_strerror(res));
            monitor->error_count++;
        } else {
            printf("SUCCESS: %s is up!\n", monitor->url);
            monitor->error_count = 0; // Reset error count if the site is up
        }

        curl_easy_cleanup(curl);
    }
}

void display_report(Monitor *monitors) {
    printf("\n--- Uptime Report ---\n");
    for(int i = 0; i < URL_COUNT; i++) {
        printf("Site: %s, Error Count: %d\n", monitors[i].url, monitors[i].error_count);
    }
    printf("---------------------\n");
}

int main() {
    Monitor monitors[URL_COUNT] = {
        {"http://example.com", 0},
        {"http://google.com", 0},
        {"http://nonexistentwebsite.fake", 0},
        {"http://github.com", 0},
        {"http://stackoverflow.com", 0}
    };

    while(1) {
        for(int i = 0; i < URL_COUNT; i++) {
            check_site(&monitors[i]);
            if(monitors[i].error_count >= MAX_ERROR_COUNT) {
                printf("ALERT: %s has been down (%d errors)!\n", monitors[i].url, monitors[i].error_count);
            }
        }

        display_report(monitors);

        sleep(SLEEP_INTERVAL);
    }

    return 0;
}