//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define TIMEOUT 5
#define CHECK_INTERVAL 60

void log_status(const char *url, int status_code) {
    FILE *logfile = fopen("uptime_log.txt", "a");
    if (logfile != NULL) {
        time_t now = time(NULL);
        fprintf(logfile, "[%s] URL: %s | Status Code: %d\n", ctime(&now), url, status_code);
        fclose(logfile);
    } else {
        printf("Log file could not be opened.\n");
    }
}

int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            printf("curl request failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1;
        }

        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        return response_code;
    }
    
    curl_global_cleanup();
    return -1;
}

void monitor_websites(const char *urls[], int num_urls) {
    while (1) {
        for (int i = 0; i < num_urls; i++) {
            int status = check_url(urls[i]);
            if (status == -1) {
                printf("Error checking URL: %s\n", urls[i]);
            } else {
                printf("Checked URL: %s | Status Code: %d\n", urls[i], status);
                log_status(urls[i], status);
            }
        }
        printf("Waiting for %d seconds before the next check...\n", CHECK_INTERVAL);
        sleep(CHECK_INTERVAL);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <url1> <url2> ... <urlN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *urls[MAX_URLS];
    int num_urls = argc - 1;
    
    if(num_urls > MAX_URLS) {
        printf("Maximum of %d URLs can be monitored at a time!\n", MAX_URLS);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < num_urls; i++) {
        urls[i] = argv[i + 1];
    }

    printf("Starting uptime monitor for %d websites. Logging to uptime_log.txt...\n", num_urls);
    monitor_websites(urls, num_urls);

    return EXIT_SUCCESS;
}