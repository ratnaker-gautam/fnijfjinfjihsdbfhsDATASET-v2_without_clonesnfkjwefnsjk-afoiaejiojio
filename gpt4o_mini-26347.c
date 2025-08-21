//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define MAX_LENGTH 256

typedef struct {
    char url[MAX_LENGTH];
    int status; // 0=down, 1=up
} Website;

typedef struct {
    Website websites[MAX_URLS];
    int count;
} WebsiteList;

void initialize_websites(WebsiteList *list) {
    printf("Welcome to the Magical Website Uptime Monitor!\n");
    printf("Please enter up to %d URLs to monitor (type 'done' to finish):\n", MAX_URLS);
    
    list->count = 0;
    while (list->count < MAX_URLS) {
        printf("Enter URL %d: ", list->count + 1);
        char input[MAX_LENGTH];
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "done") == 0) {
            break;
        }

        strncpy(list->websites[list->count].url, input, MAX_LENGTH);
        list->websites[list->count].status = -1; // -1 means unknown
        list->count++;
    }
}

int check_website_status(const char *url) {
    CURL *curl;
    CURLcode res;
    
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We do not need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);
        
        res = curl_easy_perform(curl);
        
        long response_code;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        
        curl_easy_cleanup(curl);
        
        return (res == CURLE_OK && response_code == 200) ? 1 : 0;
    }
    return 0;
}

void monitor_websites(WebsiteList *list) {
    while (1) {
        printf("\nChecking website statuses...\n");
        for (int i = 0; i < list->count; i++) {
            list->websites[i].status = check_website_status(list->websites[i].url);
            if (list->websites[i].status == 1) {
                printf("Website [%s] is UP! 🌐\n", list->websites[i].url);
            } else {
                printf("Website [%s] is DOWN! 🚫\n", list->websites[i].url);
            }
        }
        
        // Sleep for 10 seconds before the next check
        sleep(10);
    }
}

int main() {
    WebsiteList list;

    // Initialize the websites to monitor
    initialize_websites(&list);

    // Start monitoring websites
    monitor_websites(&list);

    return 0;
}