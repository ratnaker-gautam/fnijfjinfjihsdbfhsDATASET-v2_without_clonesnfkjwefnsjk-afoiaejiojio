//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define URL "http://example.com"  // Change this URL to the desired website
#define LOG_FILE "uptime_log.txt"
#define CHECK_INTERVAL 60           // Time interval in seconds between checks

void log_status(const char *status) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%s\n", status);
    fclose(file);
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb;  // Ignore the data received
}

void check_website_status() {
    CURL *curl;
    CURLcode res;
    struct curl_slist *headers = NULL;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            log_status("ERROR: Failed to connect to the website.");
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if (response_code == 200) {
                log_status("SUCCESS: Website is up.");
            } else {
                char status[50];
                snprintf(status, sizeof(status), "WARNING: Website returned code: %ld", response_code);
                log_status(status);
            }
        }

        // Cleanup
        curl_easy_cleanup(curl);
    } else {
        log_status("ERROR: Failed to initialize CURL.");
    }
}

int main() {
    while (1) {
        check_website_status();
        sleep(CHECK_INTERVAL);  // Wait for the defined interval before checking again
    }
    return 0;
}