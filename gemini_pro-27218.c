//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Configuration
#define URL "https://example.com"
#define INTERVAL 600 // 10 minutes
#define THRESHOLD 3 // 3 consecutive failures

// Global variables
int failures = 0;
CURL *curl;

// Function to check website status
int check_website() {
    CURLcode res;
    long response_code;

    // Perform the HTTP request
    res = curl_easy_perform(curl);

    // Check the response code
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Return 1 if the response code is not 200 (OK)
    return (response_code != 200);
}

// Function to configure the CURL object
void configure_curl() {
    // Initialize the CURL object
    curl = curl_easy_init();

    // Set the URL
    curl_easy_setopt(curl, CURLOPT_URL, URL);

    // Set the timeout
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, INTERVAL);

    // Set the user agent
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Website Uptime Monitor");

    // Set the follow location option
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    // Set the write function
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
}

// Main function
int main() {
    // Configure the CURL object
    configure_curl();

    // Loop forever
    while (1) {
        // Check the website status
        int status = check_website();

        // Increment the failure count if the website is down
        if (status) {
            failures++;
        } else {
            failures = 0;
        }

        // Print the status
        printf("Website status: %s\n", status ? "Down" : "Up");

        // Check if the website has been down for more than the threshold
        if (failures >= THRESHOLD) {
            // Send an alert
            printf("Alert! Website has been down for more than %d minutes.\n", THRESHOLD * INTERVAL / 60);
        }

        // Sleep for the specified interval
        sleep(INTERVAL);
    }

    // Cleanup the CURL object
    curl_easy_cleanup(curl);

    return 0;
}