//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define CHECK_INTERVAL 60 // Check website status every 60 seconds
#define TIMEOUT 10 // Timeout for cURL requests in seconds

char* website_url = "https://example.com"; // Change this to the website you want to monitor
char* log_file = "website_status.log"; // Change this to the log file path

FILE* log_fp; // File pointer for logging

size_t write_data(void* buffer, size_t size, size_t nmemb, void* userp) {
    return fwrite(buffer, size, nmemb, (FILE*)userp);
}

int main() {
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website_url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, log_fp);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, NULL);

        log_fp = fopen(log_file, "w");
        if (!log_fp) {
            printf("Error: Failed to open log file.\n");
            exit(1);
        }

        while (1) {
            res = curl_easy_perform(curl);
            if (res!= CURLE_OK) {
                fprintf(log_fp, "Error: %s\n", curl_easy_strerror(res));
            }

            fclose(log_fp);
            log_fp = fopen(log_file, "a");

            sleep(CHECK_INTERVAL);
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}