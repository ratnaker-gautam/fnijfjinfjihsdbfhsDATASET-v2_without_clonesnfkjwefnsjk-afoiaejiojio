//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom data structure to store website information
typedef struct website {
    char* url;
    int status_code;
    time_t last_checked;
} website;

// Function to check the status code of a website
int check_website(website* w) {
    CURL *curl;
    CURLcode res;
    long response_code;

    // Initialize the curl session
    curl = curl_easy_init();
    if (curl == NULL) {
        fprintf(stderr, "Error initializing curl session\n");
        return -1;
    }

    // Set the URL to visit
    curl_easy_setopt(curl, CURLOPT_URL, w->url);

    // Follow redirects
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    // Perform the request
    res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "Error performing request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return -1;
    }

    // Get the response code
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
    curl_easy_cleanup(curl);

    // Update the website status code
    w->status_code = response_code;

    // Update the last checked time
    w->last_checked = time(NULL);

    printf("Checked %s: Status code %ld\n", w->url, response_code);
    return 0;
}

int main() {
    // Create an array of websites to monitor
    website websites[] = {
        {"https://example.com", 0, 0},
        {"https://google.com", 0, 0},
        {"https://twitter.com", 0, 0},
    };

    // Set the interval between checks (in seconds)
    int interval = 60;

    // Continuously monitor the websites
    while (1) {
        // Check each website in the array
        for (int i = 0; i < sizeof(websites) / sizeof(website); i++) {
            if (check_website(&websites[i]) != 0) {
                fprintf(stderr, "Error checking website %s\n", websites[i].url);
                continue;
            }
        }

        // Sleep for the specified interval
        sleep(interval);
    }

    return 0;
}