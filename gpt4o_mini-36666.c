//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 50
#define MAX_LENGTH 256

typedef struct {
    char url[MAX_LENGTH];
    int status;
} Website;

void initialize_websites(Website *websites, int *count) {
    // Add websites to monitor here
    strcpy(websites[*count].url, "http://example.com");
    (*count)++;
    strcpy(websites[*count].url, "http://google.com");
    (*count)++;
    strcpy(websites[*count].url, "http://nonexistentwebsite.xyz");
    (*count)++;
}

int check_website_status(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);
        
        res = curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        
        curl_easy_cleanup(curl);

        if(res == CURLE_OK && (response_code == 200 || response_code == 301 || response_code == 302)) {
            return 1; // Site is up
        } else {
            return 0; // Site is down
        }
    }
    return -1; // Error with curl
}

void print_status(Website *websites, int count) {
    printf("\nWebsite Uptime Monitor\n");
    printf("======================\n");
    for (int i = 0; i < count; i++) {
        printf("URL: %s | Status: %s\n", websites[i].url, 
            websites[i].status ? "UP" : "DOWN");
    }
    printf("======================\n");
}

int main() {
    Website websites[MAX_URLS];
    int count = 0;
    int interval = 10; // Check every 10 seconds
    int running = 1;

    initialize_websites(websites, &count);

    while (running) {
        printf("Checking website statuses...\n");
        
        for (int i = 0; i < count; i++) {
            websites[i].status = check_website_status(websites[i].url);
        }

        print_status(websites, count);
        sleep(interval);
    }

    return 0;
}