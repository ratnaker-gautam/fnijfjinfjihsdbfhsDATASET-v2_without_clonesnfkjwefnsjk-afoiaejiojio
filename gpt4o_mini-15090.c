//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <time.h>

#define MAX_URLS 100
#define MAX_RESPONSE_TIME 15 // in seconds

typedef struct {
    char url[256];
    int status; // 0 = down, 1 = up
    double response_time; // in seconds
} SiteStatus;

SiteStatus sites[MAX_URLS];
int site_count = 0;

void load_sites_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open the URL list file. Exiting...");
        exit(EXIT_FAILURE);
    }

    while (fgets(sites[site_count].url, sizeof(sites[site_count].url), file) && site_count < MAX_URLS) {
        // Remove newline character from URL
        sites[site_count].url[strcspn(sites[site_count].url, "\n")] = 0;
        sites[site_count].status = 0; // initially set status to down
        sites[site_count].response_time = 0.0;
        site_count++;
    }

    fclose(file);
}

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    (void)userp; // avoid unused parameter warning
    return size * nmemb; // we don't actually use the response
}

void check_website(SiteStatus *site) {
    CURL *curl;
    CURLcode res;
    clock_t start_time;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // we only want the HTTP response header
        start_time = clock();
        
        res = curl_easy_perform(curl);
        
        site->response_time = (double)(clock() - start_time) / CLOCKS_PER_SEC;

        if(res != CURLE_OK) {
            printf("Failed to access %s: %s\n", site->url, curl_easy_strerror(res));
            site->status = 0; // down
        } else {
            site->status = 1; // up
            printf("Website %s is UP (Response time: %.2f seconds)\n", site->url, site->response_time);
        }

        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

void monitor_websites(int interval) {
    while (1) {
        printf("\nChecking website statuses...\n");
        for (int i = 0; i < site_count; i++) {
            check_website(&sites[i]);
        }
        printf("Sleeping for %d seconds...\n", interval);
        sleep(interval);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url_listing_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_sites_from_file(argv[1]);
    printf("Loaded %d websites for monitoring.\n", site_count);

    monitor_websites(MAX_RESPONSE_TIME);
    
    return EXIT_SUCCESS;
}