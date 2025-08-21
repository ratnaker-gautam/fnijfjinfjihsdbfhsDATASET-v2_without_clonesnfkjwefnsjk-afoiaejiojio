//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <time.h>

#define NUM_URLS 5
#define MAX_LENGTH 256

typedef struct {
    char url[MAX_LENGTH];
    int is_up;
} Website;

void initialize_websites(Website websites[]) {
    strcpy(websites[0].url, "http://www.google.com");
    strcpy(websites[1].url, "http://www.github.com");
    strcpy(websites[2].url, "http://www.stackoverflow.com");
    strcpy(websites[3].url, "http://www.nonexistentwebsite.xyz");
    strcpy(websites[4].url, "http://www.reddit.com");
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    (void) userdata; // Unused variable
    return size * nmemb;
}

int check_website_status(const char *url) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        if (res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            return (response_code == 200) ? 1 : 0;
        } else {
            return 0; // Error occurred
        }
    }
    return 0; // Failed to initialize curl
}

void monitor_websites(Website websites[], int num_websites) {
    for (int i = 0; i < num_websites; i++) {
        websites[i].is_up = check_website_status(websites[i].url);
        printf("Website: %s is %s\n", websites[i].url, websites[i].is_up ? "UP" : "DOWN");
    }
}

void log_status(const Website websites[], int num_websites) {
    FILE *log_file = fopen("website_status.log", "a");
    if (log_file == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        return;
    }

    time_t now;
    time(&now);
    fprintf(log_file, "Status check at %s", ctime(&now));
    
    for (int i = 0; i < num_websites; i++) {
        fprintf(log_file, "Website: %s is %s\n", websites[i].url, websites[i].is_up ? "UP" : "DOWN");
    }
    fclose(log_file);
}

int main() {
    Website websites[NUM_URLS];
    initialize_websites(websites);

    while (1) {
        printf("\n--- Sherlock's Reliable Website Uptime Monitor ---\n");
        monitor_websites(websites, NUM_URLS);
        log_status(websites, NUM_URLS);
        sleep(60); // Wait for 60 seconds before the next check
    }

    // Cleanup curl global environment
    curl_global_cleanup();
    return 0;
}