//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define URL_LIST_SIZE 5
#define TIMEOUT 5L

// Function to check if a URL is accessible
int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only need the header
        // Perform the request
        res = curl_easy_perform(curl);
        // Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return 0; // URL not accessible
        }
        // Get the response code
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);

        return (response_code == 200); // Return 1 if OK, else 0
    }
    return 0;
}

// Utility to get the current timestamp as a string
const char* get_current_time() {
    static char time_string[20];
    time_t now = time(NULL);
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return time_string;
}

int main() {
    const char *urls[URL_LIST_SIZE] = {
        "http://google.com",
        "http://example.com",
        "http://nonexistenturl.xyz",
        "http://github.com",
        "http://openai.com"
    };

    printf("Website Uptime Monitor\n");
    printf("=======================\n");
    
    for (int i = 0; i < URL_LIST_SIZE; i++) {
        printf("[%s] Checking: %s... ", get_current_time(), urls[i]);
        int result = check_url(urls[i]);
        if (result) {
            printf("Status: UP\n");
        } else {
            printf("Status: DOWN\n");
        }
    }

    return 0;
}