//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_WEBSITES 10
#define BUFFER_SIZE 256

typedef struct {
    char url[BUFFER_SIZE];
    int uptime;
} Website;

Website websites[MAX_WEBSITES];
int website_count = 0;

pthread_mutex_t mutex;

void *check_website(void *arg) {
    Website *website = (Website *)arg;
    CURL *curl;
    CURLcode res;

    while (1) {
        curl = curl_easy_init();
        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, website->url);
            curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // HEAD request
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);
            res = curl_easy_perform(curl);

            pthread_mutex_lock(&mutex);
            if (res == CURLE_OK) {
                website->uptime = 1;
                printf("Website %s is UP\n", website->url);
            } else {
                website->uptime = 0;
                printf("Website %s is DOWN\n", website->url);
            }
            pthread_mutex_unlock(&mutex);
            
            curl_easy_cleanup(curl);
        }
        sleep(5); // Check every 5 seconds
    }

    return NULL;
}

void setup_websites() {
    strcpy(websites[0].url, "http://www.example.com");
    strcpy(websites[1].url, "http://www.google.com");
    strcpy(websites[2].url, "http://www.github.com");
    website_count = 3; // Set the number of websites
}

int main() {
    pthread_t threads[MAX_WEBSITES];
    setup_websites();
    
    printf("Starting website uptime monitor...\n");

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < website_count; i++) {
        websites[i].uptime = -1; // Initialize uptime status
        if (pthread_create(&threads[i], NULL, check_website, (void *)&websites[i]) != 0) {
            fprintf(stderr, "Error creating thread for %s\n", websites[i].url);
            return 1;
        }
    }

    for (int i = 0; i < website_count; i++) {
        pthread_join(threads[i], NULL); // Wait for all threads to finish (they won't in this case)
    }

    pthread_mutex_destroy(&mutex);
    return 0; // Never reached in this program
}