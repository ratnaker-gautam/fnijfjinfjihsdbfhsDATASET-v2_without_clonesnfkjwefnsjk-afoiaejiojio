//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define MAX_URL_LEN 256
#define CHECK_INTERVAL 10 // Check every 10 seconds
#define URL_COUNT 5

typedef struct {
    char url[MAX_URL_LEN];
    int status; // 0: down, 1: up
} Site;

void check_site_status(Site *site) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L); // 5 seconds timeout
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            site->status = 1; // Site is up
        } else {
            site->status = 0; // Site is down
        }

        curl_easy_cleanup(curl);
    }
}

void display_status(Site *sites, int count) {
    printf("\nCurrent Site Status:\n");
    for(int i = 0; i < count; i++) {
        printf("URL: %s - Status: %s\n", sites[i].url, sites[i].status ? "UP" : "DOWN");
    }
    printf("\n");
}

void log_status(Site *sites, int count) {
    FILE *file = fopen("site_status.log", "a");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(file, "Log Time: %s", ctime(&now));
    for(int i = 0; i < count; i++) {
        fprintf(file, "URL: %s - Status: %s\n", sites[i].url, sites[i].status ? "UP" : "DOWN");
    }
    fclose(file);
}

int main() {
    Site sites[URL_COUNT] = {
        {"https://www.example.com", -1},
        {"https://www.google.com", -1},
        {"https://www.github.com", -1},
        {"https://www.stackoverflow.com", -1},
        {"https://www.nonexistentwebsite.xyz", -1}
    };

    while (1) {
        for(int i = 0; i < URL_COUNT; i++) {
            check_site_status(&sites[i]);
        }
        
        display_status(sites, URL_COUNT);
        log_status(sites, URL_COUNT);
        
        sleep(CHECK_INTERVAL); // wait for the specified interval
    }

    return 0;
}