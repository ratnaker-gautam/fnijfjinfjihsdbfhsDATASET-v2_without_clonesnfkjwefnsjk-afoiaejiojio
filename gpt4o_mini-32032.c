//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define URL_LENGTH 256
#define INITIAL_CHECK_INTERVAL 5 // in seconds
#define CHECK_COUNT 3

typedef struct {
    char url[URL_LENGTH];
    int down_count;
    int up_count;
} Website;

Website websites[MAX_URLS];
int website_count = 0;

void load_websites(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }

    while (fgets(websites[website_count].url, URL_LENGTH, file) && website_count < MAX_URLS) {
        websites[website_count].url[strcspn(websites[website_count].url, "\n")] = 0; // Remove newline
        websites[website_count].down_count = 0;
        websites[website_count].up_count = 0;
        website_count++;
    }

    fclose(file);
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    int http_code = 0;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // we don't need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
        
        res = curl_easy_perform(curl);
        
        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        }

        curl_easy_cleanup(curl);
    }

    return http_code;
}

void log_status(const char *url, const char *status) {
    FILE *log_file = fopen("uptime_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "[%ld] %s is %s\n", time(NULL), url, status);
        fclose(log_file);
    }
}

void monitor_websites() {
    while (1) {
        for (int i = 0; i < website_count; i++) {
            int http_code = check_website(websites[i].url);
            
            if (http_code >= 200 && http_code < 400) {
                websites[i].up_count++;
                websites[i].down_count = 0;
                log_status(websites[i].url, "UP");
            } else {
                websites[i].down_count++;
                websites[i].up_count = 0;
                log_status(websites[i].url, "DOWN");
            }

            // If the site is DOWN for three consecutive checks, log to another file
            if (websites[i].down_count >= CHECK_COUNT) {
                log_status(websites[i].url, "DOWN for multiple checks");
            }
        }
        sleep(INITIAL_CHECK_INTERVAL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename_with_urls>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    load_websites(argv[1]);
    monitor_websites();

    return 0;
}