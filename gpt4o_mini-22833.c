//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define URL "http://example.com"
#define SLEEP_DURATION 5

void perform_check(const char *url) {
    CURL *curl;
    CURLcode res;
    
    // Declare the state of love, "alive" or "lost"
    const char *state;

    // Initialize cURL
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want to check HEAD

        // Perform the request
        res = curl_easy_perform(curl);

        // Check the result of the request
        if(res == CURLE_OK) {
            long http_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            if(http_code == 200) {
                state = "alive";  // The love that endures
            } else {
                state = "lost";   // The tragic fate of lovers
            }
        } else {
            state = "lost"; // The connection was fated to fail
        }

        // Cleanup
        curl_easy_cleanup(curl);
    }

    // Output the current state of the website
    printf("Romeo and Juliet's love, the website '%s' is: %s\n", url, state);
}

int main() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two star-crossed lovers' website we shall glean.\n");
    
    while(1) {
        perform_check(URL);
        printf("Awaiting the next check, like lovers waiting to meet...\n");
        sleep(SLEEP_DURATION); // For the duration of love, time stands still
    }

    return 0;
}