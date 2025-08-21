//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define MAX_URLS 10
#define MAX_URL_LENGTH 256
#define CHECK_INTERVAL 60 // in seconds
#define LOG_FILE "uptime_log.txt"

struct UrlStatus {
    char url[MAX_URL_LENGTH];
    int is_up;
};

void log_status(struct UrlStatus *urls, int count) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    time_t now;
    time(&now);
    fprintf(log_file, "Log Time: %s", ctime(&now));

    for (int i = 0; i < count; i++) {
        fprintf(log_file, "URL: %s is %s\n", urls[i].url, urls[i].is_up ? "UP" : "DOWN");
    }
  
    fprintf(log_file, "\n");
    fclose(log_file);
}

int check_url(const char *url) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Timeout after 10 seconds

        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        return (res == CURLE_OK);
    }
  
    return 0;
}

void monitor_sites(struct UrlStatus *urls, int count) {
    while (1) {
        for (int i = 0; i < count; i++) {
            urls[i].is_up = check_url(urls[i].url);
        }

        log_status(urls, count);
        sleep(CHECK_INTERVAL);
    }
}

int main() {
    struct UrlStatus urls[MAX_URLS];
    int url_count = 0;
    char input[MAX_URL_LENGTH];

    printf("Welcome to the Website Uptime Monitor!\n");
    printf("Please enter up to %d URLs (type 'done' to finish):\n", MAX_URLS);

    // Input URLs
    while (url_count < MAX_URLS) {
        printf("Enter URL: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Strip the newline character

        if (strcmp(input, "done") == 0) {
            break;
        }

        strncpy(urls[url_count].url, input, MAX_URL_LENGTH);
        urls[url_count].is_up = 0; // Initialize status as unknown
        url_count++;
    }

    if (url_count == 0) {
        printf("No URLs entered. Exiting.\n");
        return EXIT_FAILURE;
    }

    printf("Monitoring the following URLs:\n");
    for (int i = 0; i < url_count; i++) {
        printf("- %s\n", urls[i].url);
    }

    monitor_sites(urls, url_count);

    return 0;
}