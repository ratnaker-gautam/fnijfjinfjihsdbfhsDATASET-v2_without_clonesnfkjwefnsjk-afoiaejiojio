//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <pthread.h>
#include <time.h>

#define MAX_URLS 10
#define SLEEP_INTERVAL 30
#define TIMEOUT 5

typedef struct {
    char url[256];
    int is_up;
} Website;

Website websites[MAX_URLS];
int website_count = 0;

void log_status(const char* url, int is_up) {
    FILE* log_file = fopen("uptime_log.txt", "a");
    if (log_file != NULL) {
        time_t now = time(NULL);
        char* time_str = ctime(&now);
        time_str[strlen(time_str) - 1] = '\0'; // Remove newline character
        fprintf(log_file, "[%s] %s is %s\n", time_str, url, is_up ? "UP" : "DOWN");
        fclose(log_file);
    } else {
        fprintf(stderr, "Error opening log file.\n");
    }
}

void* monitor_website(void* arg) {
    Website* site = (Website*)arg;

    while (1) {
        CURL* curl;
        CURLcode res;
        
        curl = curl_easy_init();
        if(curl) {
            curl_easy_setopt(curl, CURLOPT_URL, site->url);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
            // Perform the request
            res = curl_easy_perform(curl);
            
            if (res == CURLE_OK) {
                long response_code;
                curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
                site->is_up = (response_code >= 200 && response_code < 400);
            } else {
                site->is_up = 0; // Failed to connect or another error
            }

            curl_easy_cleanup(curl);
        }

        // Log the status
        log_status(site->url, site->is_up);
        
        // Sleep interval before next check
        sleep(SLEEP_INTERVAL);
    }

    return NULL;
}

void load_websites(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(websites[website_count].url, sizeof(websites[website_count].url), file) != NULL) {
        websites[website_count].url[strcspn(websites[website_count].url, "\n")] = 0; // Remove newline
        websites[website_count].is_up = 0; // Initialize status
        if (++website_count >= MAX_URLS) {
            break; // Avoid overflow
        }
    }
    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <websites_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_websites(argv[1]);
    
    printf("Starting the paranoid website uptime monitor...\n");

    pthread_t threads[MAX_URLS];

    for (int i = 0; i < website_count; i++) {
        if (pthread_create(&threads[i], NULL, monitor_website, &websites[i])) {
            fprintf(stderr, "Error creating thread for %s\n", websites[i].url);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < website_count; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}