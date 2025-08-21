//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define URL "https://example.com"
#define LOG_FILE "uptime_log.txt"
#define CHECK_INTERVAL 10 // seconds
#define MAX_RETRIES 3

void log_status(const char *url, int status_code, const char *timestamp) {
    FILE *log_file;

    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Unable to open log file");
        return;
    }

    fprintf(log_file, "Timestamp: %s, URL: %s, Status Code: %d\n", timestamp, url, status_code);
    fclose(log_file);
}

int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want the response code
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1; // Error occurred
        }

        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        return response_code; // Return the HTTP status code
    }

    return -1; // Initialization failed
}

void wait_before_next_check(int seconds) {
    printf("Waiting for %d seconds before the next check...\n", seconds);
    sleep(seconds);
}

void get_current_time(char *buffer, size_t size) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

int main() {
    char timestamp[20];
    int retries;
    int status_code;

    printf("Website Uptime Monitor\n");
    printf("Monitoring %s every %d seconds...\n", URL, CHECK_INTERVAL);

    while (1) {
        retries = 0;
        while (retries < MAX_RETRIES) {
            status_code = check_url(URL);

            if (status_code == 200) {
                get_current_time(timestamp, sizeof(timestamp));
                log_status(URL, status_code, timestamp);
                printf("Website is up! Status Code: %d - Logged at %s\n", status_code, timestamp);
                break; // Exit the retry loop
            } else {
                get_current_time(timestamp, sizeof(timestamp));
                log_status(URL, status_code, timestamp);
                printf("Website is down! Status Code: %d - Logged at %s\n", status_code, timestamp);
                retries++;
                wait_before_next_check(CHECK_INTERVAL);
            }
        }
        
        if (retries == MAX_RETRIES) {
            printf("Max retries reached for %s. Moving to the next check...\n", URL);
        }
        
        wait_before_next_check(CHECK_INTERVAL);
    }

    return 0; // Program should never reach here
}