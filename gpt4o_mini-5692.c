//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>
#include <pthread.h>

#define MAX_URLS 10
#define BUFFER_SIZE 256
#define CHECK_INTERVAL 60 // Check every 60 seconds

// Structure to hold URL and its status
typedef struct {
    char url[BUFFER_SIZE];
    int status; // 0 for down, 1 for up
} UrlStatus;

// Global array of URL statuses
UrlStatus urls[MAX_URLS];
int url_count = 0;

// Mutex for thread safety
pthread_mutex_t lock;

// Function to check the status of a single URL
void* check_url_status(void* arg) {
    UrlStatus* url_status = (UrlStatus*)arg;
    CURL* curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url_status->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Set timeout for the request

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            pthread_mutex_lock(&lock);
            url_status->status = 0; // URL is down
            pthread_mutex_unlock(&lock);
        } else {
            pthread_mutex_lock(&lock);
            url_status->status = 1; // URL is up
            pthread_mutex_unlock(&lock);
        }
        
        curl_easy_cleanup(curl);
    }
    return NULL;
}

// Function to display the statuses of the URLs
void display_statuses() {
    pthread_mutex_lock(&lock);
    printf("\nURL Status Report:\n");
    for(int i = 0; i < url_count; i++) {
        printf("URL: %s - Status: %s\n", urls[i].url, urls[i].status ? "Up" : "Down");
    }
    pthread_mutex_unlock(&lock);
}

// Function to check URLs in a loop
void* monitor_urls(void* arg) {
    while(1) {
        for(int i = 0; i < url_count; i++) {
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, check_url_status, (void*)&urls[i]);
            pthread_detach(thread_id);
        }
        
        sleep(CHECK_INTERVAL);
        display_statuses();
    }
    return NULL;
}

// Function to read URLs from a file
void read_urls(const char* filename) {
    FILE* file = fopen(filename, "r");
    if(!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    while(fgets(urls[url_count].url, BUFFER_SIZE, file) && url_count < MAX_URLS) {
        // Remove newline character from the URL
        urls[url_count].url[strcspn(urls[url_count].url, "\n")] = 0;
        urls[url_count].status = -1; // Unknown status
        url_count++;
    }
    
    fclose(file);
}

int main(int argc, char* argv[]) {
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <url-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_mutex_init(&lock, NULL);
    read_urls(argv[1]);
    
    pthread_t monitor_thread;
    pthread_create(&monitor_thread, NULL, monitor_urls, NULL);
    
    // Wait for the monitoring thread to finish (it won't)
    pthread_join(monitor_thread, NULL);
    
    pthread_mutex_destroy(&lock);
    return EXIT_SUCCESS;
}