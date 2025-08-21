//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define URL "http://example.com" // Change this to the URL you want to monitor
#define LOGFILE "uptime_log.txt"
#define CHECK_INTERVAL 10 // Check every 10 seconds
#define MAX_ATTEMPTS 5

void log_status(const char *url, int status_code) {
    FILE *file = fopen(LOGFILE, "a");
    if (file) {
        time_t now = time(NULL);
        fprintf(file, "%s - %s: %d\n", ctime(&now), url, status_code);
        fclose(file);
    } else {
        fprintf(stderr, "Failed to open log file.\n");
    }
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        res = curl_easy_perform(curl);

        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1; // Indicate failure
        }

        // Get the response code
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);

        return response_code; // Return the HTTP status code
    }
    return -1; // Indicate failure
}

void monitor_website(const char *url) {
    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        int status_code = check_website(url);

        if (status_code != -1) {
            log_status(url, status_code);
            if (status_code == 200) {
                printf("%s is up (HTTP %ld)\n", url, status_code);
            } else {
                printf("%s is down (HTTP %ld)\n", url, status_code);
            }
        } else {
            printf("Failed to check %s\n", url);
        }

        attempts++;
        sleep(CHECK_INTERVAL);
    }
}

int main(int argc, char *argv[]) {
    printf("Starting website uptime monitor for %s\n", URL);
    monitor_website(URL);
    printf("Monitoring complete for %s. Check %s for details.\n", URL, LOGFILE);
    return 0;
}