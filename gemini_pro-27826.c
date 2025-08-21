//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

// Custom data structure to store website information
typedef struct website_info {
    char *url;
    int status_code;
    time_t last_checked;
} website_info;

// Function to check the status code of a website
int check_website(website_info *website) {
    CURL *curl;
    CURLcode res;
    char error_buffer[CURL_ERROR_SIZE] = {0};

    // Initialize cURL
    curl = curl_easy_init();
    if (curl == NULL) {
        fprintf(stderr, "Error initializing cURL\n");
        return -1;
    }

    // Set the URL to check
    curl_easy_setopt(curl, CURLOPT_URL, website->url);

    // Follow redirects
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    // Set the error buffer
    curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, error_buffer);

    // Execute the request
    res = curl_easy_perform(curl);

    // Get the status code
    long response_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Store the status code and the time of the check
    website->status_code = (int)response_code;
    website->last_checked = time(NULL);

    // Cleanup cURL
    curl_easy_cleanup(curl);

    // Return the status code
    return website->status_code;
}

// Function to print the website information
void print_website_info(website_info *website) {
    printf("URL: %s\n", website->url);
    printf("Status Code: %d\n", website->status_code);
    printf("Last Checked: %s\n", ctime(&website->last_checked));
}

// Main function
int main() {
    // Create an array of website information
    website_info websites[] = {
        {"https://www.google.com", 0, 0},
        {"https://www.facebook.com", 0, 0},
        {"https://www.amazon.com", 0, 0}
    };

    // Check the status code of each website
    int num_websites = sizeof(websites) / sizeof(website_info);
    for (int i = 0; i < num_websites; i++) {
        check_website(&websites[i]);
    }

    // Print the website information
    for (int i = 0; i < num_websites; i++) {
        print_website_info(&websites[i]);
    }

    return 0;
}