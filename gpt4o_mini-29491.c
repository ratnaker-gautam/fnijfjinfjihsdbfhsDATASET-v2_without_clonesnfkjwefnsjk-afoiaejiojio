//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <pthread.h>
#include <time.h>

#define URL "http://example.com"
#define LOG_FILE "uptime_log.txt"
#define CHECK_INTERVAL 10 // seconds
#define MAX_LOG_ENTRIES 100

pthread_mutex_t log_mutex;

void log_status(const char* status) {
    pthread_mutex_lock(&log_mutex);

    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        time_t now = time(NULL);
        fprintf(log_file, "%s: %s\n", ctime(&now), status);
        fclose(log_file);
    }

    pthread_mutex_unlock(&log_mutex);
}

void* monitor_website(void* arg) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        while (1) {
            curl_easy_setopt(curl, CURLOPT_URL, URL);
            curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Don't need body
            res = curl_easy_perform(curl);

            if (res != CURLE_OK) {
                log_status("Website is DOWN");
            } else {
                log_status("Website is UP");
            }

            sleep(CHECK_INTERVAL);
        }
        curl_easy_cleanup(curl);
    }
    return NULL;
}

int main() {
    pthread_t monitor_thread;
    pthread_mutex_init(&log_mutex, NULL);

    // Start the website monitor on a separate thread
    if (pthread_create(&monitor_thread, NULL, monitor_website, NULL) != 0) {
        fprintf(stderr, "Failed to create monitoring thread\n");
        return EXIT_FAILURE;
    }

    // This main thread could handle other tasks
    // In this simple demo, we will just wait for the monitor to finish
    pthread_join(monitor_thread, NULL);

    pthread_mutex_destroy(&log_mutex);
    return EXIT_SUCCESS;
}