//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define TIMEOUT 5
#define ERROR_LOG "error_log.txt"

typedef struct {
    char url[256];
    int up;
    time_t last_checked;
} Site;

Site sites[MAX_URLS];
int site_count = 0;

void log_error(const char *message) {
    FILE *file = fopen(ERROR_LOG, "a");
    if (file) {
        fprintf(file, "%s\n", message);
        fclose(file);
    }
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb; // Ignore response body
}

int check_site(const char *url) {
    CURL *curl;
    CURLcode res;
    int is_up = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        res = curl_easy_perform(curl);
        
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            is_up = (response_code >= 200 && response_code < 400); // Check for HTTP 2xx or 3xx
        } else {
            log_error(curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }
    
    curl_global_cleanup();
    return is_up;
}

void add_site(const char *url) {
    if (site_count < MAX_URLS) {
        strncpy(sites[site_count].url, url, sizeof(sites[site_count].url) - 1);
        sites[site_count].url[sizeof(sites[site_count].url) - 1] = '\0';
        sites[site_count].up = -1; // -1 indicates not checked yet
        sites[site_count].last_checked = time(NULL);
        site_count++;
    } else {
        printf("Maximum site count reached.\n");
    }
}

void display_status() {
    printf("\n=== Website Uptime Status ===\n");
    for (int i = 0; i < site_count; i++) {
        printf("Site: %s is %s\n", sites[i].url, sites[i].up ? "UP" : "DOWN");
    }
    printf("=============================\n\n");
}

void monitor_sites() {
    while (1) {
        for (int i = 0; i < site_count; i++) {
            sites[i].up = check_site(sites[i].url);
            sites[i].last_checked = time(NULL);
        }
        display_status();
        sleep(10); // Check every 10 seconds
    }
}

int main() {
    printf("=== Futuristic Website Uptime Monitor ===\n");

    // Sample URLs for testing
    add_site("http://example.com");
    add_site("http://google.com");
    add_site("http://nonexistent.website.notfound"); // Example of a site that doesn't exist

    monitor_sites();

    return 0;
}