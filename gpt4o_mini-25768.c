//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URL_LENGTH 256
#define MAX_ATTEMPTS 3
#define SLEEP_INTERVAL 5

typedef struct {
    char url[MAX_URL_LENGTH];
    int status; // 0: down, 1: up
} Website;

void print_status(const Website *website) {
    const char *status_message = website->status == 1 ? "UP" : "DOWN";
    printf("Website: %s is currently %s\n", website->url, status_message);
}

int check_website_status(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            curl_easy_cleanup(curl);
            return 0; // down
        }

        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        return (response_code >= 200 && response_code < 400) ? 1 : 0; // up or down
    }
    return 0; // failure in initialization, consider as down
}

void monitor_websites(Website *websites, int count) {
    while (1) {
        for (int i = 0; i < count; i++) {
            int attempts = 0;
            int status = 0;

            while (attempts < MAX_ATTEMPTS) {
                status = check_website_status(websites[i].url);
                if (status == 1 || status == 0) {
                    break; // Status determined
                }
                attempts++;
                sleep(SLEEP_INTERVAL); // wait before retry
            }

            websites[i].status = status;
            print_status(&websites[i]);
        }
        sleep(SLEEP_INTERVAL); // wait before the next round of checks
    }
}

int main() {
    Website websites[] = {
        {"https://www.google.com", 0},
        {"https://www.example.com", 0},
        {"https://www.facebook.com", 0},
    };

    int website_count = sizeof(websites) / sizeof(websites[0]);

    printf("Starting Website Uptime Monitor...\n");
    monitor_websites(websites, website_count);

    return 0;
}