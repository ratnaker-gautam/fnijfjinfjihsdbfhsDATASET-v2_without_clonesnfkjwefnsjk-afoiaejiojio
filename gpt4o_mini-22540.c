//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>
#include <pthread.h>

#define MAX_URLS 10
#define CHECK_INTERVAL 30 // in seconds
#define LOG_FILE "uptime_log.txt"

typedef struct {
    char *url;
    int is_up;
} Website;

Website websites[MAX_URLS];
int website_count = 0;
pthread_mutex_t log_mutex;

void log_status(const char *url, int status) {
    pthread_mutex_lock(&log_mutex);
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file != NULL) {
        time_t now = time(NULL);
        fprintf(log_file, "[%s] Website: %s is %s\n", ctime(&now), url, status ? "UP" : "DOWN");
        fclose(log_file);
    }
    pthread_mutex_unlock(&log_mutex);
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb; // We don't need the response body
}

void *check_website(void *arg) {
    Website *website = (Website *)arg;
    CURL *curl;
    CURLcode res;

    while (1) {
        curl = curl_easy_init();
        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, website->url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
            curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't want the body
            res = curl_easy_perform(curl);

            if (res == CURLE_OK) {
                website->is_up = 1;
            } else {
                website->is_up = 0;
            }
            log_status(website->url, website->is_up);
            curl_easy_cleanup(curl);
        }
        sleep(CHECK_INTERVAL);
    }
    return NULL;
}

void load_websites() {
    // Load websites into the array (in a real application this could come from a file or user input)
    websites[0].url = "http://example.com";
    websites[1].url = "http://example.org";
    websites[2].url = "http://example.net";
    
    website_count = 3; // Set the number of websites to monitor
}

int main() {
    pthread_t threads[MAX_URLS];

    if (pthread_mutex_init(&log_mutex, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return EXIT_FAILURE;
    }

    load_websites();

    for (int i = 0; i < website_count; ++i) {
        websites[i].is_up = 0; // Initialize website status
        if (pthread_create(&threads[i], NULL, check_website, (void *)&websites[i]) != 0) {
            printf("Failed to create thread for %s\n", websites[i].url);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish (they won't since they run indefinitely)
    for (int i = 0; i < website_count; ++i) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&log_mutex);
    return EXIT_SUCCESS;
}