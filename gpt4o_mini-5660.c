//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define TIMEOUT 5
#define LOG_FILE "uptime_log.txt"

typedef struct {
    char url[256];
    int status;
    char last_checked[30];
} Site;

void log_status(Site *site) {
    FILE *logfile = fopen(LOG_FILE, "a");
    if (logfile) {
        fprintf(logfile, "Site: %s | Status: %s | Last Checked: %s\n",
                site->url,
                site->status == 0 ? "UP" : "DOWN",
                site->last_checked);
        fclose(logfile);
    } else {
        printf("Could not open log file for writing.\n");
    }
}

int check_site(Site *site) {
    CURL *curl;
    CURLcode res;
    long http_code = 0;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        res = curl_easy_perform(curl);
        
        if(res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            site->status = (http_code >= 200 && http_code < 400) ? 0 : 1; // 0 for UP, 1 for DOWN
        } else {
            site->status = 1;  // Assume DOWN if curl fails
        }

        curl_easy_cleanup(curl);
    }
    
    // Get current time for logging purpose
    time_t now = time(NULL);
    struct tm *tstruct = localtime(&now);
    strftime(site->last_checked, sizeof(site->last_checked), "%Y-%m-%d %H:%M:%S", tstruct);

    log_status(site);
    return site->status;
}

void monitor_sites(Site *sites, int count) {
    int i;
    while(1) {
        for(i = 0; i < count; i++) {
            printf("Checking %s...\n", sites[i].url);
            check_site(&sites[i]);
        }
        printf("Waiting for the next check...\n");
        sleep(60); // Wait for a minute before next check
    }
}

int main() {
    Site sites[MAX_URLS];
    int count = 0;

    // Post-apocalyptic world - Sites chosen for survival
    strcpy(sites[count++].url, "http://survivorshub.com");
    strcpy(sites[count++].url, "http://laststand.com");
    strcpy(sites[count++].url, "http://scavenger'ssanctuary.org");
    
    printf("Welcome to the Uptime Monitor of the Wasteland.\n");
    printf("Continually checking the status of crucial sites...\n");

    // Start monitoring the sites
    monitor_sites(sites, count);
    
    return 0;
}