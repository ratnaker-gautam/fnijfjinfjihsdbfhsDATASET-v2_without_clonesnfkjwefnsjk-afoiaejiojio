//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

// Our custom data structure to hold the website's data
typedef struct website {
    char *url;
    int status_code;
    time_t last_checked;
} website;

// Our callback function for libcurl
size_t write_callback(char *ptr, size_t size, size_t nmemb, void *userdata) {
    // We don't need to do anything with the data, so just return the size
    return size * nmemb;
}

// Function to check the status code of a website
int check_website(website *site) {
    CURL *curl;
    CURLcode res;

    // Initialize the curl session
    curl = curl_easy_init();
    if (!curl) {
        printf("Error initializing curl session\n");
        return -1;
    }

    // Set the URL of the website
    curl_easy_setopt(curl, CURLOPT_URL, site->url);

    // Perform the request and get the status code
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        printf("Error performing request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return -1;
    }

    // Get the status code
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &site->status_code);

    // Cleanup the curl session
    curl_easy_cleanup(curl);

    // Update the last checked time
    site->last_checked = time(NULL);

    // Return the status code
    return site->status_code;
}

// Function to print the status of a website
void print_website_status(website *site) {
    printf("Website: %s\n", site->url);
    printf("Status code: %d\n", site->status_code);
    printf("Last checked: %s\n", ctime(&site->last_checked));
}

// Main function
int main() {
    // Initialize the websites array
    website websites[] = {
        {"https://www.google.com", 0, 0},
        {"https://www.facebook.com", 0, 0},
        {"https://www.twitter.com", 0, 0},
    };

    // Initialize curl
    curl_global_init(CURL_GLOBAL_ALL);

    // Check the status of each website
    for (int i = 0; i < sizeof(websites) / sizeof(website); i++) {
        check_website(&websites[i]);
    }

    // Print the status of each website
    for (int i = 0; i < sizeof(websites) / sizeof(website); i++) {
        print_website_status(&websites[i]);
    }

    // Cleanup curl
    curl_global_cleanup();

    return 0;
}