//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <time.h>

#define MAX_URLS 10
#define BUFFER_SIZE 2048

typedef struct {
    char *url;
    int uptime; // in seconds
    int down_time; // in seconds
    time_t last_checked;
} Website;

void log_status(Website *site, const char *status) {
    FILE *log_file = fopen("uptime_monitor.log", "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }

    time_t now = time(NULL);
    fprintf(log_file, "[%s] Website: %s Status: %s\n", ctime(&now), site->url, status);
    fclose(log_file);
}

void check_website(Website *site) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want the header
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            site->uptime += 1;
            log_status(site, "UP");
        } else {
            site->down_time += 1;
            log_status(site, "DOWN");
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}

void display_status(Website *sites, int count) {
    printf("\n--- Website Status Report ---\n");
    for(int i = 0; i < count; i++) {
        printf("Website: %s | Uptime: %d s | Downtime: %d s\n", 
               sites[i].url, sites[i].uptime, sites[i].down_time);
    }
    printf("-----------------------------\n");
}

void init_websites(Website *sites) {
    sites[0].url = "http://example.com";
    sites[1].url = "http://nonexistentwebsite12345.com"; // Should show down
    sites[2].url = "http://google.com";
    sites[3].url = "http://github.com";
    sites[4].url = "http://thisurldoesnotexist.xyz"; // Should show down
    for(int i = 0; i < MAX_URLS; i++) {
        sites[i].uptime = 0;
        sites[i].down_time = 0;
    }
}

int main() {
    Website websites[MAX_URLS];
    init_websites(websites);
    
    while(1) {
        for(int i = 0; i < MAX_URLS; i++) {
            if (strlen(websites[i].url) > 0) {
                check_website(&websites[i]);
            }
        }
        display_status(websites, MAX_URLS);
        sleep(60); // Sleep for 60 seconds before checking again
    }
    
    return 0;
}