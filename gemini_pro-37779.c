//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define MAX_URL_LEN 256

// Function to check the status of a URL
int check_url(char *url) {
    CURL *curl;
    CURLcode res;

    // Initialize the CURL library
    curl = curl_easy_init();
    if (curl == NULL) {
        fprintf(stderr, "Error initializing CURL\n");
        return -1;
    }

    // Set the URL to be checked
    curl_easy_setopt(curl, CURLOPT_URL, url);

    // Set the timeout for the request
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

    // Set the user agent for the request
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Website Uptime Monitor");

    // Perform the request
    res = curl_easy_perform(curl);

    // Check the response code
    long response_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Cleanup the CURL library
    curl_easy_cleanup(curl);

    // Return the response code
    return (int)response_code;
}

// Function to monitor a list of URLs
void monitor_urls(char *urls[], int num_urls) {
    int i;
    int response_code;

    // Check each URL in the list
    for (i = 0; i < num_urls; i++) {
        // Check the URL
        response_code = check_url(urls[i]);

        // Print the URL and the response code
        printf("URL: %s - Response Code: %d\n", urls[i], response_code);
    }
}

int main() {
    // List of URLs to monitor
    char *urls[] = {
        "https://www.google.com",
        "https://www.facebook.com",
        "https://www.amazon.com",
        "https://www.microsoft.com",
        "https://www.apple.com"
    };

    // Number of URLs to monitor
    int num_urls = 5;

    // Monitor the URLs
    monitor_urls(urls, num_urls);

    return 0;
}