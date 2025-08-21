//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define CHECK_INTERVAL 10 // Check every 10 seconds

void check_website_status(const char *url) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want the header
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L); // Set timeout for connection

        res = curl_easy_perform(curl);
        
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if(response_code == 200) {
                printf("✅ %s is UP! \n", url);
            } else {
                printf("❌ %s is DOWN! (HTTP Response Code: %ld)\n", url, response_code);
            }
        } else {
            printf("❌ %s is DOWN! (Curl error: %s)\n", url, curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Could not initialize CURL for %s\n", url);
    }
}

void clear_screen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

int main() {
    char *urls[MAX_URLS] = {
        "http://www.example.com",
        "http://www.google.com",
        "http://www.github.com",
        "http://www.stackoverflow.com",
        "http://www.reddit.com",
        "http://www.nonexistentwebsite.com", // Test with a non-existing URL
        "http://www.python.org",
        "http://www.example.org",
        "http://www.amazon.com",
        "http://www.microsoft.com"
    };

    printf("🔍 Starting Website Uptime Monitor... 🚀\n\n");

    while(1) {
        clear_screen();
        printf("📡 Monitoring the following websites:\n");

        for(int i = 0; i < MAX_URLS; i++) {
            printf(" - %s\n", urls[i]);
        }

        printf("\nChecking statuses every %d seconds...\n", CHECK_INTERVAL);

        for(int i = 0; i < MAX_URLS; i++) {
            check_website_status(urls[i]);
        }

        printf("\nWaiting for the next check...\n");
        sleep(CHECK_INTERVAL);
    }
    
    return 0;
}