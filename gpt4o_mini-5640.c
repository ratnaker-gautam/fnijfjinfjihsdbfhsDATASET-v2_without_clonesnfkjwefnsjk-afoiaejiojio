//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define URL "http://example.com"
#define TIMEOUT 5
#define MAX_ATTEMPTS 3

// Function to log uptime status
void log_status(const char *url, int status_code) {
    FILE *fp = fopen("uptime.log", "a");
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);

    char time_str[26];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
    
    if (fp != NULL) {
        fprintf(fp, "[%s] URL: %s Status: %d\n", time_str, url, status_code);
        fclose(fp);
    } else {
        fprintf(stderr, "Failed to open log file.\n");
    }
}

// Function to check website status
int check_website(const char *url) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);  // Don't need the body
        res = curl_easy_perform(curl);
        
        long response_code;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        
        return (int)response_code;
    }
    return -1;
}

// Function to monitor uptime
void monitor_website(const char *url, int attempts) {
    for (int i = 1; i <= attempts; i++) {
        printf("Attempt %d of %d to check %s...\n", i, attempts, url);
        int status_code = check_website(url);

        if (status_code >= 200 && status_code < 400) {
            printf("Website is up! Status code: %d\n", status_code);
            log_status(url, status_code);
            return;
        } else {
            printf("Attempt %d failed! Status code: %d\n", i, status_code);
            if (i < attempts) {
                sleep(2);  // Wait before retrying
            }
        }
    }
    printf("Website is down! Recorded status after %d attempts.\n", attempts);
    log_status(url, -1);  // Log as down
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];
    fprintf(stdout, "Starting uptime monitor for: %s\n", url);

    while (1) {
        monitor_website(url, MAX_ATTEMPTS);
        sleep(10);  // Check every 10 seconds
    }

    return EXIT_SUCCESS;
}