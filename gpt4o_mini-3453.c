//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URL_LENGTH 256
#define MAX_URLS 10
#define SLEEP_INTERVAL 10 // Time to sleep in seconds.

typedef struct {
    char url[MAX_URL_LENGTH];
    int status;
} Website;

typedef struct {
    Website websites[MAX_URLS];
    int count;
} Monitor;

// Function Prototypes
void init_monitor(Monitor *monitor);
void add_website(Monitor *monitor, const char *url);
void check_websites(Monitor *monitor);
void print_status(Monitor *monitor);
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *data);
int get_website_status(const char *url);

int main() {
    Monitor monitor;
    init_monitor(&monitor);
    
    // Kindred spirits, we declare our websites!
    add_website(&monitor, "http://example.com");
    add_website(&monitor, "http://romeoandjuliet.com");
    add_website(&monitor, "http://shakespeare.org");
    
    // An eternal watch begins upon these characters!
    while (1) {
        check_websites(&monitor);
        print_status(&monitor);
        sleep(SLEEP_INTERVAL);
    }

    return 0;
}

// Initialize the monitor with zero websites
void init_monitor(Monitor *monitor) {
    monitor->count = 0;
}

// Add a website to the monitor
void add_website(Monitor *monitor, const char *url) {
    if (monitor->count < MAX_URLS) {
        strncpy(monitor->websites[monitor->count].url, url, MAX_URL_LENGTH - 1);
        monitor->websites[monitor->count].url[MAX_URL_LENGTH - 1] = '\0';
        monitor->websites[monitor->count].status = 0; // Unknown status
        monitor->count++;
    } else {
        printf("Alas! Too many sites to watch in this tragedy!\n");
    }
}

// Check the status of all websites
void check_websites(Monitor *monitor) {
    for (int i = 0; i < monitor->count; i++) {
        monitor->websites[i].status = get_website_status(monitor->websites[i].url);
    }
}

// Print the current status of all monitored websites
void print_status(Monitor *monitor) {
    printf("\n--- Website Uptime Status ---\n");
    for (int i = 0; i < monitor->count; i++) {
        printf("%s is ", monitor->websites[i].url);
        if (monitor->websites[i].status == 1) {
            printf("alive! A joy beyond compare.\n");
        } else if (monitor->websites[i].status == 0) {
            printf("cursed with downtime.\n");
        } else {
            printf("uncertain, a mystery yet unsolved.\n");
        }
    }
}

// HTTP request to determine website availability
int get_website_status(const char *url) {
    CURL *curl;
    CURLcode res;
    int status_code = -1;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        curl_easy_setopt(curl, CURLOPT_HEADER, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
        
        res = curl_easy_perform(curl);
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            status_code = (response_code == 200) ? 1 : 0;
        }
        curl_easy_cleanup(curl);
    }
    
    return status_code;
}