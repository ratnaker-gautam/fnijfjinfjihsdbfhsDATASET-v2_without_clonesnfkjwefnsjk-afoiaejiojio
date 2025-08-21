//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 100
#define TIMEOUT 5

typedef struct {
    char url[256];
    int success;
    time_t lastChecked;
} Website;

void printUptime(Website websites[], int count) {
    printf("\nWebsite Uptime Monitor Report:\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("URL: %s | Status: %s | Last Checked: %s", 
            websites[i].url, 
            websites[i].success ? "UP" : "DOWN", 
            ctime(&(websites[i].lastChecked)));
    }
    printf("---------------------------------------------------\n");
}

int checkWebsite(const char *url) {
    CURL *curl;
    CURLcode res;
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want the header
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
        
        // Check on the response code for success (HTTP response code 200)
        return (res == CURLE_OK) ? 1 : 0;
    }
    return 0;
}

int main() {
    Website websites[MAX_URLS];
    int count = 0;
    char input[256];
    time_t currentTime;

    printf("Welcome to the Website Uptime Monitor!\n");
    printf("--------------------------------------------------\n");
    printf("Enter URLs to monitor (type 'exit' to finish):\n");

    while (1) {
        printf("URL %d: ", count + 1);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        } else if (count >= MAX_URLS) {
            printf("Maximum URL limit reached!\n");
            continue;
        }

        strcpy(websites[count].url, input);
        websites[count].success = 0;
        websites[count].lastChecked = time(NULL);
        count++;
    }

    while (1) {
        printf("\nMonitoring URLs...\n");
        for (int i = 0; i < count; i++) {
            websites[i].success = checkWebsite(websites[i].url);
            websites[i].lastChecked = time(NULL);
        }

        printUptime(websites, count);
        sleep(30); // Wait for 30 seconds before next check
    }

    return 0;
}