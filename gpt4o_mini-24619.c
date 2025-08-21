//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define USER_AGENT "Uptime Monitor/1.0"

typedef struct {
    char *url;
    int status_code;
    time_t last_checked;
} URLStatus;

void check_url(URLStatus *url_status) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url_status->url);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, USER_AGENT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            printf("Failed to check URL: %s, error: %s\n", url_status->url, curl_easy_strerror(res));
            url_status->status_code = -1; // Indicating an error
        } else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            url_status->status_code = (int)response_code;
        }
        url_status->last_checked = time(NULL);
        curl_easy_cleanup(curl);
    }
}

void print_status(URLStatus *url_status) {
    char time_buffer[80];
    struct tm *tm_info;

    tm_info = localtime(&(url_status->last_checked));
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);

    if (url_status->status_code == -1) {
        printf("URL: %s was not reachable!\n", url_status->url);
    } else {
        printf("URL: %s returned status code: %d at %s\n", url_status->url, url_status->status_code, time_buffer);
    }
}

int main(int argc, char *argv[]) {
    // Do we have URLs to monitor?
    if (argc < 2 || argc > MAX_URLS + 1) {
        fprintf(stderr, "Usage: %s <url1> <url2> ... <url%d>\n", argv[0], MAX_URLS);
        return 1;
    }

    // Initialize the URLStatus array
    URLStatus url_statuses[MAX_URLS];
    int url_count = argc - 1;

    for (int i = 0; i < url_count; i++) {
        url_statuses[i].url = argv[i + 1];
        url_statuses[i].status_code = 0;
        url_statuses[i].last_checked = 0;
    }

    // Monitor the URLs repeatedly
    while (1) {
        printf("\nChecking URLs...\n");
        for (int i = 0; i < url_count; i++) {
            check_url(&url_statuses[i]);
            print_status(&url_statuses[i]);
        }

        // Let's breathe for a while before the next check
        printf("Waiting for 10 seconds before the next check...\n");
        sleep(10);
    }

    return 0;
}