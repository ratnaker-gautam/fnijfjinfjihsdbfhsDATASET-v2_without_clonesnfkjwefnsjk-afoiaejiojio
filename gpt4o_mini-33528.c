//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 10
#define MAX_URL_LENGTH 256
#define CHECK_INTERVAL 5 // seconds
#define TIMEOUT 10 // seconds

typedef struct {
    char url[MAX_URL_LENGTH];
    int status;
} Monitor;

void print_status(Monitor *monitors, int num_monitors) {
    system("clear"); // clear the terminal for a fresh look
    printf("┌───────────────────────────────────────────┐\n");
    printf("│           Cyberpunk Uptime Monitor       │\n");
    printf("├───────────────────────────────────────────┤\n");
    
    for (int i = 0; i < num_monitors; i++) {
        printf("│ %-40s │ Status: %s\n", 
            monitors[i].url, 
            monitors[i].status == 200 ? "Online" : "Offline");
    }
    
    printf("└───────────────────────────────────────────┘\n");
}

int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;
    
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        res = curl_easy_perform(curl);
        
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return 0; // assume offline on error
        }
        
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
    }
    
    curl_global_cleanup();
    return response_code;
}

void monitor_websites(Monitor *monitors, int num_monitors) {
    while (1) {
        for (int i = 0; i < num_monitors; i++) {
            monitors[i].status = check_url(monitors[i].url);
        }
        print_status(monitors, num_monitors);
        sleep(CHECK_INTERVAL);
    }
}

int main() {
    Monitor monitors[MAX_URLS];
    int num_monitors = 0;
    
    // Example URLs - replace these with real websites or add your own
    const char *urls[] = {
        "http://example.com", 
        "http://example.org", 
        "http://example.net",
        "http://nonexistent.website"
    };
    
    num_monitors = sizeof(urls) / sizeof(urls[0]);
    
    for (int i = 0; i < num_monitors && i < MAX_URLS; i++) {
        strncpy(monitors[i].url, urls[i], MAX_URL_LENGTH);
        monitors[i].status = 0; // default status to 0 (offline)
    }
    
    printf("Initializing the Cyberpunk Uptime Monitor...\n");
    sleep(1);
    monitor_websites(monitors, num_monitors);
    
    return 0;
}