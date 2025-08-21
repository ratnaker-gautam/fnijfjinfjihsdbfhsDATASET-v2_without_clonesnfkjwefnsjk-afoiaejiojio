//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 100
#define MAX_LENGTH 256

typedef struct {
    char url[MAX_LENGTH];
    int status_code;
    time_t last_checked;
} Website;

void check_website(Website *site) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body, just the header
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // set a timeout of 10 seconds

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            printf("Failed to connect to %s: %s\n", site->url, curl_easy_strerror(res));
            site->status_code = -1; // represent failure
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            site->status_code = (int)response_code;
            printf("Checked %s, Status Code: %ld\n", site->url, response_code);
        }

        site->last_checked = time(NULL); // Update the last checked time
        curl_easy_cleanup(curl);
    } else {
        printf("Failed to initialize CURL for %s\n", site->url);
    }
}

void display_status(Website sites[], int count) {
    printf("\nUptime Monitor Status:\n");
    for (int i = 0; i < count; i++) {
        printf("URL: %s, Status: %d, Last Checked: %s", 
               sites[i].url, 
               sites[i].status_code,
               ctime(&sites[i].last_checked));
    }
    printf("\n");
}

int main() {
    Website websites[MAX_URLS];
    int count = 0;

    printf("Website Uptime Monitor\n");
    printf("======================\n");

    // Add some URLs for monitoring
    strncpy(websites[count++].url, "http://example.com", MAX_LENGTH);
    strncpy(websites[count++].url, "http://nonexistentwebsite.fake", MAX_LENGTH);
    strncpy(websites[count++].url, "http://google.com", MAX_LENGTH);
    strncpy(websites[count++].url, "http://github.com", MAX_LENGTH);
    
    while (1) {
        for (int i = 0; i < count; i++) {
            check_website(&websites[i]);
        }
        display_status(websites, count);
        sleep(60); // wait for 60 seconds before the next check
    }

    return 0;
}