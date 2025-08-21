//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define URL "http://example.com" // Replace with the website you want to monitor
#define LOGFILE "uptime_log.txt"
#define CHECK_INTERVAL 60 // Check every 60 seconds

// Function to log the result to the logfile
void log_result(const char *message) {
    FILE *fp = fopen(LOGFILE, "a");
    if (fp == NULL) {
        perror("Error opening logfile");
        return;
    }
    time_t now = time(NULL);
    fprintf(fp, "[%s] %s\n", ctime(&now), message);
    fclose(fp);
}

// Function to check the website uptime
int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    int is_up = 0;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Do not download body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Timeout after 10 seconds
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if(response_code == 200) {
                // Website is up
                is_up = 1;
                log_result("Website is up.");
            } else {
                // Website is down
                char message[50];
                snprintf(message, sizeof(message), "Website returned HTTP %ld", response_code);
                log_result(message);
            }
        } else {
            // Unable to connect
            log_result("Website is down. Unable to connect.");
        }
        curl_easy_cleanup(curl);
    }
    return is_up;
}

int main() {
    printf("Starting website uptime monitor for %s...\n", URL);
    log_result("Uptime monitor started.");

    while (1) {
        int website_status = check_website(URL);
        if (website_status) {
            printf("Check successful: %s is up.\n", URL);
        } else {
            printf("Check failed: %s is down.\n", URL);
        }
        sleep(CHECK_INTERVAL); // Wait for the defined interval before checking again
    }

    return 0; // This point will never be reached
}