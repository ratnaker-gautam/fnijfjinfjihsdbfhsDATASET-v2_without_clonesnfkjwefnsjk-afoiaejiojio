//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include <unistd.h>

#define URL_SIZE 256
#define RESPONSE_BUFFER_SIZE 2048

// Global variable to hold the URL to monitor
char monitored_url[URL_SIZE];

// Function to set the URL to monitor
void set_url() {
    printf("Enter the URL to monitor (e.g., http://example.com): ");
    fgets(monitored_url, URL_SIZE, stdin);
    // Remove newline character from input
    monitored_url[strcspn(monitored_url, "\n")] = 0;
}

// Function to check website status
int check_website_status() {
    CURL *curl;
    CURLcode res;
    long response_code;
    
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, monitored_url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Only headers
        res = curl_easy_perform(curl);
        
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return 0;
        }
        
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        
        return (response_code == 200) ? 1 : 0; // Return 1 for up, 0 for down
    }
    
    return 0; // Failed to initialize curl
}

// Surprise output function
void surprise_output(int status) {
    if (status) {
        printf("🎉 Surprise! %s is UP! 🎉\n", monitored_url);
    } else {
        printf("😱 Oh no! %s is DOWN! 😱\n", monitored_url);
    }
}

int main() {
    set_url();
    
    printf("Monitoring the status of %s every 5 seconds...\n", monitored_url);
    
    while (1) {
        // Check the website status
        int status = check_website_status();
        surprise_output(status);
        
        // Little surprise: Random number adventure
        int random_adventure = rand() % 100;
        if (random_adventure < 10) {
            printf("🌈 A rainbow appears! What a lucky day!\n");
        } else if (random_adventure < 20) {
            printf("🐕 A dog walks by! Such a friendly pup!\n");
        } else if (random_adventure < 30) {
            printf("🎈 A balloon floats past! Wish it luck!\n");
        } else {
            printf("✨ Keep watching! Something magical might happen!\n");
        }
        
        sleep(5); // Sleep for 5 seconds before the next check
    }
    
    return 0;
}