//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define CHECK_INTERVAL 10 // seconds
#define TIMEOUT 5 // seconds

// Struct to hold URL and its status
typedef struct {
    char url[256];
    int status; // 0 = down, 1 = up
} UrlStatus;

// Function to check the status of a given URL
int check_url(const char* url) {
    CURL *curl;
    CURLcode res;
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
        return (res == CURLE_OK) ? 1 : 0;
    } 
    return 0;
}

// Function to log the statuses to a file
void log_status(const UrlStatus* urls, int count) {
    FILE *file = fopen("uptime_log.txt", "a");
    if (!file) {
        perror("Unable to open log file");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "URL: %s - Status: %s\n", urls[i].url, urls[i].status ? "UP" : "DOWN");
    }
    fclose(file);
}

// Function to read URLs from the file
int read_urls(const char* filename, UrlStatus* urls) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open URL file");
        return -1;
    }
    int count = 0;
    while (count < MAX_URLS && fscanf(file, "%255s", urls[count].url) == 1) {
        urls[count].status = 0; // Initialize status as unknown
        count++;
    }
    fclose(file);
    return count;
}

// Main function to monitor website uptime
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    UrlStatus urls[MAX_URLS];
    int url_count = read_urls(argv[1], urls);
    if (url_count < 0) {
        return EXIT_FAILURE;
    }

    while (1) {
        for (int i = 0; i < url_count; i++) {
            urls[i].status = check_url(urls[i].url);
        }

        log_status(urls, url_count);
        sleep(CHECK_INTERVAL);
    }

    return EXIT_SUCCESS;
}