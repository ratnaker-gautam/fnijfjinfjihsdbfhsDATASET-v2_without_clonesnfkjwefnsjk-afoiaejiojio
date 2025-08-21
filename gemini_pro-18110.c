//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>
#include <stdbool.h>

typedef struct {
    char *url;
    int response_code;
    time_t last_checked;
} website_t;

int main(int argc, char *argv[]) {
    // Initialize cURL
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Initialize website struct
    website_t website;
    website.url = argv[1];

    // Main loop
    while (true) {
        // Get current time
        time_t now = time(NULL);

        // Check if it's time to check the website
        if (difftime(now, website.last_checked) > 60) {
            // Perform HTTP GET request
            CURL *curl = curl_easy_init();
            curl_easy_setopt(curl, CURLOPT_URL, website.url);
            long http_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

            // Update website struct
            website.response_code = http_code;
            website.last_checked = now;

            // Cleanup cURL
            curl_easy_cleanup(curl);

            // Print status
            printf("Website %s is %s\n", website.url, http_code == 200 ? "up" : "down");
        }

        // Sleep for 60 seconds
        sleep(60);
    }

    // Cleanup cURL
    curl_global_cleanup();

    return 0;
}