//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

// Custom data structure to store website information
typedef struct {
    char *url;
    int last_status_code;
    int consecutive_failures;
} website_info;

// Function to check the status code of a website
int check_website(website_info *website) {
    CURL *curl;
    CURLcode res;

    // Initialize CURL
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error initializing CURL\n");
        return -1;
    }

    // Set URL
    curl_easy_setopt(curl, CURLOPT_URL, website->url);

    // Set timeout
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

    // Follow redirects
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1);

    // Get response code
    res = curl_easy_perform(curl);

    // Get status code
    long status_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);

    // Cleanup
    curl_easy_cleanup(curl);

    // Store status code
    website->last_status_code = (int)status_code;

    // Check if website is up
    if (status_code == 200) {
        // Website is up
        website->consecutive_failures = 0;
        return 1;
    } else {
        // Website is down
        website->consecutive_failures++;
        return 0;
    }
}

// Function to monitor websites
void monitor_websites(website_info *websites, int num_websites) {
    // Loop forever
    while (1) {
        // Check each website
        for (int i = 0; i < num_websites; i++) {
            // Check website status
            int status = check_website(&websites[i]);

            // Print status
            printf("%s: %s\n", websites[i].url, status ? "Up" : "Down");

            // Send alert if website is down
            if (!status && websites[i].consecutive_failures >= 3) {
                // Send alert
                printf("Alert: %s is down\n", websites[i].url);
            }
        }

        // Sleep for a minute
        sleep(60);
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <website1> <website2> ...\n", argv[0]);
        return 1;
    }

    // Get number of websites
    int num_websites = argc - 1;

    // Create array of website info
    website_info websites[num_websites];

    // Initialize website info
    for (int i = 0; i < num_websites; i++) {
        websites[i].url = argv[i + 1];
        websites[i].last_status_code = -1;
        websites[i].consecutive_failures = 0;
    }

    // Monitor websites
    monitor_websites(websites, num_websites);

    return 0;
}