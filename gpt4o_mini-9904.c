//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define BUFFER_SIZE 256
#define TIMEOUT 5

// Structure to hold URL and status information
typedef struct {
    char url[BUFFER_SIZE];
    int status_code;
} UrlStatus;

// Function prototype declarations
void check_url(UrlStatus* url_status);
void print_report(UrlStatus* status_array, int count);

int main() {
    printf("🚨 Welcome to the Uptime Monitor! 🚨\n");
    printf("Hold onto your seats, we're about to check some websites!\n");
    
    UrlStatus url_status[MAX_URLS];
    int url_count = 0;

    // User input to gather URLs
    while (url_count < MAX_URLS) {
        printf("Enter URL #%d (or type 'exit' to finish): ", url_count + 1);
        fgets(url_status[url_count].url, BUFFER_SIZE, stdin);
        url_status[url_count].url[strcspn(url_status[url_count].url, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(url_status[url_count].url, "exit") == 0) {
            break; // Exit if user types 'exit'
        }

        url_count++;
    }

    printf("🔍 Checking the status of %d URLs...\n", url_count);
    
    // Loop through each URL and check its status
    for (int i = 0; i < url_count; i++) {
        check_url(&url_status[i]);
    }

    // Print a detailed report of the results
    print_report(url_status, url_count);

    return 0;
}

void check_url(UrlStatus* url_status) {
    CURL *curl;
    CURLcode res;
    
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url_status->url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // HEAD request to fetch status only
        
        // Perform the request
        res = curl_easy_perform(curl);
        
        // Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            url_status->status_code = -1; // Indicates an error
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            url_status->status_code = response_code;
            printf("✔️  %s responded with status code: %ld\n", url_status->url, response_code);
        }
        
        // Cleanup
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize curl.\n");
        url_status->status_code = -1; // Indicates an error
    }
    curl_global_cleanup();
}

void print_report(UrlStatus* status_array, int count) {
    printf("\n📊 Status Report 📊\n");
    printf("------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        if (status_array[i].status_code == -1) {
            printf("❌ %s - Failed to access\n", status_array[i].url);
        } else if (status_array[i].status_code >= 200 && status_array[i].status_code < 300) {
            printf("✅ %s - Status: %d (OK)\n", status_array[i].url, status_array[i].status_code);
        } else {
            printf("⚠️  %s - Status: %d (Not OK)\n", status_array[i].url, status_array[i].status_code);
        }
    }
    printf("------------------------------\n");
    printf("🥳 Monitoring Complete! 🥳\n");
}