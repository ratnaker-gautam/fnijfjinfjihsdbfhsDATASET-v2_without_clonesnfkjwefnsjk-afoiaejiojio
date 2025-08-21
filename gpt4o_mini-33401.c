//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>
#include <pthread.h>

#define NUM_MONITORS 3
#define CHECK_INTERVAL 5
#define URL_LENGTH 256
#define LOG_FILE "uptime_log.txt"

typedef struct {
    char url[URL_LENGTH];
    int id;
} Monitor;

void log_status(int id, const char* url, int status_code) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        time_t now;
        time(&now);
        fprintf(log_file, "[%s] Monitor ID: %d, URL: %s, Status Code: %d\n",
                ctime(&now), id, url, status_code);
        fclose(log_file);
    } else {
        perror("Error opening log file");
    }
}

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    return size * nmemb; // We do not need to store the response body
}

void* monitor_website(void* arg) {
    Monitor* monitor = (Monitor*)arg;
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        while (1) {
            curl_easy_setopt(curl, CURLOPT_URL, monitor->url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
            curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
            res = curl_easy_perform(curl);

            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            log_status(monitor->id, monitor->url, response_code);

            sleep(CHECK_INTERVAL);
        }
        curl_easy_cleanup(curl);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_MONITORS];
    Monitor monitors[NUM_MONITORS] = {
        {"http://example.com", 1},
        {"http://example.org", 2},
        {"http://example.net", 3}
    };

    // Initialize log file
    FILE *log_file = fopen(LOG_FILE, "w");
    fclose(log_file); // Create or clear log file

    for (int i = 0; i < NUM_MONITORS; i++) {
        if (pthread_create(&threads[i], NULL, monitor_website, (void*)&monitors[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    for (int i = 0; i < NUM_MONITORS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}