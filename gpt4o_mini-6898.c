//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define MAX_URLS 10
#define MAX_NAME_LENGTH 100
#define CHECK_INTERVAL 5 // seconds
#define REQUEST_TIMEOUT 3 // seconds

typedef struct {
    char name[MAX_NAME_LENGTH];
    char url[MAX_NAME_LENGTH];
    int status; // 0: down, 1: up
} Website;

void initialize_websites(Website* websites) {
    strcpy(websites[0].name, "OpenAI");
    strcpy(websites[0].url, "https://www.openai.com");
    
    strcpy(websites[1].name, "Google");
    strcpy(websites[1].url, "https://www.google.com");
    
    strcpy(websites[2].name, "GitHub");
    strcpy(websites[2].url, "https://www.github.com");
    
    // Add more websites if desired
    for (int i = 3; i < MAX_URLS; i++) {
        sprintf(websites[i].name, "Website%d", i + 1);
        sprintf(websites[i].url, "https://example%d.com", i + 1);
    }
}

int check_website(Website* website) {
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, REQUEST_TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        
        res = curl_easy_perform(curl);
        
        if(res != CURLE_OK) {
            website->status = 0; // down
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            website->status = (response_code == 200) ? 1 : 0; // up if response 200
        }
        
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    
    return website->status;
}

void print_status(Website* websites, int count) {
    printf("\nWebsite Status:\n");
    for (int i = 0; i < count; i++) {
        printf(" - %s (%s): %s\n", websites[i].name, websites[i].url,
               websites[i].status ? "UP" : "DOWN");
    }
}

int main() {
    Website websites[MAX_URLS];
    initialize_websites(websites);
    
    while (1) {
        printf("Checking website status...\n");
        for (int i = 0; i < MAX_URLS; i++) {
            check_website(&websites[i]);
        }
        print_status(websites, MAX_URLS);
        sleep(CHECK_INTERVAL);
    }

    return 0;
}