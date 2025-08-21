//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define LOG_FILE "uptime_log.txt"
#define SLEEP_INTERVAL 10 // Check every 10 seconds

void log_status(const char* url, int status_code) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        return;
    }

    time_t now;
    time(&now);
    fprintf(file, "[%s] URL: %s - Status Code: %d\n", ctime(&now), url, status_code);
    fclose(file);
}

int check_website(const char* url) {
    CURL *curl;
    CURLcode res;
    long http_code = 0;

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want the HTTP response code
        curl_easy_setopt(curl, CURLOPT_HEADER, 0L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L); // Timeout after 5 seconds

        res = curl_easy_perform(curl);
        if(res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        } else {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return http_code;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];
    
    printf("Starting uptime monitor for: %s\n", url);
    while (1) {
        int status_code = check_website(url);
        if (status_code >= 200 && status_code < 400) {
            printf("Website is up! Status code: %d\n", status_code);
        } else {
            printf("Website is down or returned error! Status code: %d\n", status_code);
        }
        log_status(url, status_code);
        sleep(SLEEP_INTERVAL);
    }

    return EXIT_SUCCESS;
}