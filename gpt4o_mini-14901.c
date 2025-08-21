//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define URL_COUNT 5
#define CHECK_INTERVAL 10 // Check every 10 seconds

typedef struct {
    const char *url;
    int uptime; // in seconds
    int downtime; // in seconds
    int total_checks;
} SiteStatus;

SiteStatus sites[URL_COUNT] = {
    {"http://example.com", 0, 0, 0},
    {"http://example.org", 0, 0, 0},
    {"http://example.net", 0, 0, 0},
    {"http://example.edu", 0, 0, 0},
    {"http://example.io", 0, 0, 0}
};

int check_site(SiteStatus* site) {
    CURL *curl;
    CURLcode res;
    int response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        
        if(response_code == 200) {
            return 1; // Site is up
        } else {
            return 0; // Site is down
        }
    }
    return 0; // Failed to initialize cURL
}

void update_site_status(SiteStatus* site, int status) {
    site->total_checks++;
    if (status) {
        site->uptime += CHECK_INTERVAL;
        site->downtime = 0;
    } else {
        site->downtime += CHECK_INTERVAL;
        site->uptime = 0;
    }
}

void print_site_status() {
    printf("\nSite Monitoring Report:\n");
    printf("-----------------------------------------------------\n");
    printf("%-25s %-10s %-10s %-15s\n", "URL", "Uptime", "Downtime", "Total Checks");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < URL_COUNT; i++) {
        printf("%-25s %-10d %-10d %-15d\n", sites[i].url, sites[i].uptime, sites[i].downtime, sites[i].total_checks);
    }
    printf("-----------------------------------------------------\n");
}

int main() {
    while (1) {
        for (int i = 0; i < URL_COUNT; i++) {
            int status = check_site(&sites[i]);
            update_site_status(&sites[i], status);
        }
        print_site_status();
        sleep(CHECK_INTERVAL);
    }
    return 0;
}