//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <curl/curl.h>

#define URL "http://www.example.com"
#define CHECK_INTERVAL 10 // seconds
#define MAX_RETRIES 5

int check_website_status(const char *url) {
    CURL *curl;
    CURLcode res;
    int status_code = 0;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Only check the header
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L); // Timeout after 5 seconds

        // Perform the request
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            status_code = (int)response_code;
        } else {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup
        curl_easy_cleanup(curl);
    }
    return status_code;
}

void log_result(const char *url, int status_code) {
    FILE *log_file = fopen("uptime_log.txt", "a");
    if (log_file != NULL) {
        fprintf(log_file, "Checked %s: Status Code: %d\n", url, status_code);
        fclose(log_file);
    } else {
        fprintf(stderr, "Could not open log file for writing\n");
    }
}

void monitor_website(const char *url) {
    int retries = 0;
    while (retries < MAX_RETRIES) {
        int status_code = check_website_status(url);
        
        if (status_code == 200) {
            printf("Website is up (200 OK)\n");
            log_result(url, status_code);
            retries = 0; // Reset retry count on a successful check
        } else {
            printf("Website is down or returned status: %d\n", status_code);
            log_result(url, status_code);
            retries++;
            if (retries >= MAX_RETRIES) {
                printf("Max retries reached. Notifying admin...\n");
                // Here, instead of printing, you could implement the logic 
                // to send an email or SMS notification to the admin
            }
        }
        
        sleep(CHECK_INTERVAL);
    }
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        printf("Monitoring URL: %s\n", argv[1]);
        monitor_website(argv[1]);
    } else {
        printf("No URL provided. Using default URL: %s\n", URL);
        monitor_website(URL);
    }

    return 0;
}