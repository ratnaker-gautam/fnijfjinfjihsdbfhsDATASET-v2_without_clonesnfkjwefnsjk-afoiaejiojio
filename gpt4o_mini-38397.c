//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define MAX_URLS 10
#define LOG_FILE "uptime_log.txt"
#define CHECK_INTERVAL 5

typedef struct {
    char url[256];
    int status; // 1 for UP, 0 for DOWN
    double response_time;
} Website;

void log_status(const Website *website) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        fprintf(file, "URL: %s | Status: %s | Response Time: %.2f ms\n",
                website->url,
                website->status == 1 ? "UP" : "DOWN",
                website->response_time * 1000); // Convert seconds to milliseconds
        fclose(file);
    } else {
        perror("Failed to open log file");
    }
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *data) {
    return size * nmemb; // Ignore data in this example
}

void check_website(Website *website) {
    CURL *curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        
        // Set timeout
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
        
        // Start timing
        double start_time = (double)clock()/CLOCKS_PER_SEC;
        
        CURLcode res = curl_easy_perform(curl);
        
        // End timing
        double end_time = (double)clock()/CLOCKS_PER_SEC;
        
        // Response time
        website->response_time = end_time - start_time;
        
        // Check response code
        if (res != CURLE_OK) {
            website->status = 0; // DOWN
        } else {
            long http_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            website->status = (http_code == 200) ? 1 : 0; // UP if status is 200
        }
        
        // Log the status
        log_status(website);
        
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL for %s\n", website->url);
    }
}

void monitor_websites(Website *websites, int count) {
    while (1) {
        for (int i = 0; i < count; i++) {
            check_website(&websites[i]);
        }
        sleep(CHECK_INTERVAL);
    }
}

int main() {
    Website websites[MAX_URLS] = {
        {"https://www.google.com", 0, 0},
        {"https://www.github.com", 0, 0},
        {"https://www.stackoverflow.com", 0, 0},
        {"https://nonexistent.website", 0, 0},
        {"https://www.reddit.com", 0, 0}
    };
    
    int website_count = 5;
    
    // Create or clear the log file at the beginning
    FILE *file = fopen(LOG_FILE, "w");
    if (file) {
        fclose(file);
    }

    printf("Starting website uptime monitor...\n");
    monitor_websites(websites, website_count);
    
    return 0;
}