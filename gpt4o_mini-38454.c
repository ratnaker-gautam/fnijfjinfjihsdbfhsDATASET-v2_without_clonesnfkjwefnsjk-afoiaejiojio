//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define USER_AGENT "UptimeMonitor/1.0"

// Struct to hold website information
typedef struct {
    char url[256];
    time_t last_checked;
    int reachable;
} Website;

// Function prototypes
void initialize_websites(Website *websites, int count);
void check_websites(Website *websites, int count);
void log_results(Website *websites, int count);
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata);

// Main function
int main() {
    Website websites[MAX_URLS];
    int total_websites = 3;

    initialize_websites(websites, total_websites);
    while (1) {
        check_websites(websites, total_websites);
        log_results(websites, total_websites);
        sleep(60); // Check every 60 seconds
    }

    return 0;
}

// Initializes the website URLs
void initialize_websites(Website *websites, int count) {
    strcpy(websites[0].url, "http://www.example.com");
    strcpy(websites[1].url, "http://www.example.org");
    strcpy(websites[2].url, "http://www.example.net");

    for (int i = 0; i < count; i++) {
        websites[i].last_checked = 0;
        websites[i].reachable = 0;
    }
}

// Checks the accessibility of each website
void check_websites(Website *websites, int count) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    for (int i = 0; i < count; i++) {
        websites[i].last_checked = time(NULL);
        curl = curl_easy_init();
        
        if(curl) {
            curl_easy_setopt(curl, CURLOPT_URL, websites[i].url);
            curl_easy_setopt(curl, CURLOPT_USERAGENT, USER_AGENT);
            curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body

            res = curl_easy_perform(curl);
            if (res == CURLE_OK) {
                long response_code;
                curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
                websites[i].reachable = (response_code >= 200 && response_code < 400) ? 1 : 0;
            } else {
                websites[i].reachable = 0;
            }
            curl_easy_cleanup(curl);
        }
    }
    curl_global_cleanup();
}

// Logs the results to the console
void log_results(Website *websites, int count) {
    printf("\nUptime Monitor Results:\n");
    printf("-----------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Website: %-30s ", websites[i].url);
        printf("Status: %s\n", websites[i].reachable ? "UP" : "DOWN");
        printf("Last Checked: %s", ctime(&websites[i].last_checked));
    }
    printf("-----------------------\n");
}

// Callback function for curl write
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb; // We don't need the data
}