//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_URLS 10
#define MAX_URL_LENGTH 256
#define CHECK_INTERVAL 5  // seconds

typedef struct {
    char url[MAX_URL_LENGTH];
    int status;
    time_t last_checked;
} Website;

void check_website(Website *site) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);  // Don't download body
        res = curl_easy_perform(curl);
        
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            site->status = (response_code >= 200 && response_code < 400) ? 1 : 0;  // 1: Online, 0: Offline
        } else {
            site->status = 0; // Error ocured, marking as offline
        }
        site->last_checked = time(NULL);
        curl_easy_cleanup(curl);
    }
}

void print_status(Website site) {
    char *status_text = site.status ? "Online" : "Offline";
    printf("Website: %s | Status: %s | Last Checked: %s", site.url, status_text, ctime(&site.last_checked));
}

int main() {
    Website sites[MAX_URLS] = {
        {"http://example.com", 0, 0},
        {"http://example.org", 0, 0},
        {"http://invalid-url.test", 0, 0},  // Simulating an offline website
        {"http://openai.com", 0, 0},
        {"http://github.com", 0, 0}
    };
    
    int num_sites = 5;  // Adjust based on the number of URLs added

    printf("Starting Website Uptime Monitor...\n");
    while (1) {
        for (int i = 0; i < num_sites; i++) {
            check_website(&sites[i]);
            print_status(sites[i]);
        }
        printf("Waiting for %d seconds...\n", CHECK_INTERVAL);
        sleep(CHECK_INTERVAL);
    }

    return 0;
}