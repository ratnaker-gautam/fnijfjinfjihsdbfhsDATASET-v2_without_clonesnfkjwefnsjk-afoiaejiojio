//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <time.h>

#define MAX_URLS 10
#define URL_LENGTH 256
#define SLEEP_INTERVAL 5 // in seconds

typedef struct {
    char url[URL_LENGTH];
    int response_code;
    time_t last_checked;
} Website;

void check_website(Website *website) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Don't download body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Timeout after 10 seconds

        // Perform the request
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            website->response_code = (int)response_code;
        } else {
            website->response_code = -1; // Indicate a failure in the request
        }
        
        website->last_checked = time(NULL);
        curl_easy_cleanup(curl);
    }
}

void log_status(Website *website) {
    printf("URL: %s | Response Code: %d | Last Checked: %s",
           website->url, 
           website->response_code, 
           ctime(&website->last_checked));
}

int main() {
    Website websites[MAX_URLS];
    int num_websites = 0;

    // Load websites from a configuration file or hardcoded values
    FILE *file = fopen("urls.txt", "r");
    if (file == NULL) {
        printf("Could not open file to read URLs.\n");
        return EXIT_FAILURE;
    }

    while (fgets(websites[num_websites].url, URL_LENGTH, file) && num_websites < MAX_URLS) {
        // Remove newline character
        websites[num_websites].url[strcspn(websites[num_websites].url, "\n")] = 0;
        websites[num_websites].response_code = 0; 
        websites[num_websites].last_checked = 0; 
        num_websites++;
    }
    fclose(file);

    printf("Starting Website Uptime Monitor...\n");
    while (1) {
        for (int i = 0; i < num_websites; i++) {
            check_website(&websites[i]);
            log_status(&websites[i]);
        }
        printf("\nSleeping for %d seconds...\n\n", SLEEP_INTERVAL);
        sleep(SLEEP_INTERVAL);
    }

    return EXIT_SUCCESS;
}