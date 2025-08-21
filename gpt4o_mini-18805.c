//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

// Function to perform the HTTP GET request
int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only need the headers
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            curl_easy_cleanup(curl);
            return -1; // Error occurred
        }
        long response_code;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        return response_code;
    }
    return -1; // Could not initialize curl
}

// Function to log the status to a file
void log_status(const char *url, int status) {
    FILE *file = fopen("website_status.log", "a");
    if (file) {
        time_t now = time(NULL);
        fprintf(file, "[%s] Status of %s: %d\n", ctime(&now), url, status);
        fclose(file);
    } else {
        fprintf(stderr, "Error opening log file.\n");
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];
    while (1) {
        int status_code = check_website(url);
        if (status_code < 0) {
            printf("Error checking website %s\n", url);
            log_status(url, -1);
        } else {
            printf("Website %s returned status code: %d\n", url, status_code);
            log_status(url, status_code);
        }
        sleep(60); // Wait for 60 seconds before the next check
    }

    return EXIT_SUCCESS;
}