//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom data structure to store website information and its status
struct website {
    char *url;
    int status_code;
    time_t last_checked;
};

// Function to check the website's status using libcurl
int check_website_status(struct website *website) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if (!curl) {
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, website->url);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return -1;
    }

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
    curl_easy_cleanup(curl);
    website->status_code = (int)response_code;
    return 0;
}

// Function to monitor the website's uptime
void monitor_website(struct website *website, int interval) {
    while (1) {
        // Check the website's status
        if (check_website_status(website) == 0) {
            printf("%s is up! (Status code: %d)\n", website->url, website->status_code);
        } else {
            printf("%s is down! (Status code: %d)\n", website->url, website->status_code);
        }

        // Update the last checked time
        website->last_checked = time(NULL);

        // Sleep for the specified interval
        sleep(interval);
    }
}

int main() {
    // Create a website object
    struct website website;
    website.url = "https://example.com";
    website.status_code = 0;
    website.last_checked = time(NULL);

    // Start monitoring the website
    monitor_website(&website, 60);

    return 0;
}