//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

// Function to perform a simple HTTP GET request
int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long http_code = 0;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
        curl_easy_setopt(curl, CURLOPT_HEADER, 0L);
        res = curl_easy_perform(curl);

        // Check the response code
        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            curl_easy_cleanup(curl);
            return http_code;
        } else {
            fprintf(stderr, "Curl error: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1;
        }
    }
    return -1; // Failed to initialize curl
}

// Function to log the status of the website
void log_status(const char *url, int status_code) {
    FILE *file = fopen("uptime_log.txt", "a");
    if (file) {
        if (status_code >= 200 && status_code < 400) {
            fprintf(file, "Website %s is UP, Status Code: %ld\n", url, status_code);
        } else {
            fprintf(file, "Website %s is DOWN, Status Code: %ld\n", url, status_code);
        }
        fclose(file);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];

    while (1) {
        int status_code = check_website(url);
        if (status_code != -1) {
            log_status(url, status_code);
            printf("Checked: %s, Status Code: %ld\n", url, status_code);
        } else {
            printf("Failed to check %s\n", url);
        }
        sleep(10); // Wait for 10 seconds before the next check
    }

    return EXIT_SUCCESS;
}