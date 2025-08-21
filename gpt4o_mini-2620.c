//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>
#include <time.h>

#define MAX_URLS 10
#define BUFFER_SIZE 512
#define TIME_INTERVAL 5

typedef struct {
    char url[BUFFER_SIZE];
    int is_up;
} Site;

Site sites[MAX_URLS];
int site_count = 0;
pthread_mutex_t lock;

void* monitor_site(void* arg) {
    Site* site = (Site*)arg;

    while (1) {
        CURL* curl;
        CURLcode res;

        curl = curl_easy_init();
        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, site->url);
            curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only check the headers
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // 10 seconds timeout

            res = curl_easy_perform(curl);
            pthread_mutex_lock(&lock);
            site->is_up = (res == CURLE_OK);
            pthread_mutex_unlock(&lock);
            
            curl_easy_cleanup(curl);
        }

        sleep(TIME_INTERVAL); // Wait for the defined interval before checking again
    }
    return NULL;
}

void display_status() {
    while (1) {
        pthread_mutex_lock(&lock);
        printf("\nCurrent Website Status:\n");
        for (int i = 0; i < site_count; i++) {
            printf("URL: %s - Status: %s\n", sites[i].url, sites[i].is_up ? "UP" : "DOWN");
        }
        pthread_mutex_unlock(&lock);
        sleep(TIME_INTERVAL);
    }
}

void load_configuration(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(sites[site_count].url, BUFFER_SIZE, file) && site_count < MAX_URLS) {
        // Remove newline character if present
        sites[site_count].url[strcspn(sites[site_count].url, "\n")] = 0;
        sites[site_count].is_up = 0; // Default status
        site_count++;
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    pthread_t threads[MAX_URLS];

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <config_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_mutex_init(&lock, NULL);

    load_configuration(argv[1]);

    for (int i = 0; i < site_count; i++) {
        if (pthread_create(&threads[i], NULL, monitor_site, (void*)&sites[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    display_status();

    for (int i = 0; i < site_count; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return EXIT_SUCCESS;
}