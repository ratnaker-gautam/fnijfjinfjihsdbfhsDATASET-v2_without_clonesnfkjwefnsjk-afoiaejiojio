//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>
#include <stdbool.h>

// Structure to store the website uptime monitoring data
typedef struct {
    char *url;
    time_t last_checked;
    bool is_up;
} website_uptime_data;

// Function to check the website uptime
bool check_website_uptime(website_uptime_data *data) {
    CURL *curl;
    CURLcode res;
    long response_code;

    // Initialize the CURL session
    curl = curl_easy_init();
    if (curl == NULL) {
        return false;
    }

    // Set the URL to check
    curl_easy_setopt(curl, CURLOPT_URL, data->url);

    // Set the timeout for the request
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

    // Perform the request
    res = curl_easy_perform(curl);

    // Get the response code
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Clean up the CURL session
    curl_easy_cleanup(curl);

    // Check if the website is up
    if (res == CURLE_OK && response_code == 200) {
        return true;
    } else {
        return false;
    }
}

// Function to monitor the website uptime
void monitor_website_uptime(website_uptime_data *data) {
    // Check the website uptime every 5 minutes
    while (true) {
        // Get the current time
        time_t now = time(NULL);

        // Check if it has been more than 5 minutes since the last check
        if (difftime(now, data->last_checked) >= 300) {
            // Check the website uptime
            bool is_up = check_website_uptime(data);

            // Update the last checked time and the uptime status
            data->last_checked = now;
            data->is_up = is_up;

            // Print the uptime status
            printf("%s is %s\n", data->url, is_up ? "up" : "down");
        }

        // Sleep for 1 minute
        sleep(60);
    }
}

// Main function
int main(int argc, char **argv) {
    // Check if the number of arguments is correct
    if (argc != 2) {
        printf("Usage: %s <url>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the URL from the command line arguments
    char *url = argv[1];

    // Create a website uptime data structure
    website_uptime_data data = {
        .url = url,
        .last_checked = time(NULL),
        .is_up = true
    };

    // Monitor the website uptime
    monitor_website_uptime(&data);

    return EXIT_SUCCESS;
}