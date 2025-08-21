//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define MAX_URL_LEN 1024
#define TIMEOUT 10
#define INTERVAL 60

// Function to check if a website is up
size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    char *data = (char*)ptr;
    size_t len = size * nmemb;
    printf("%.*s\n", len, data);
    return len;
}

int is_website_up(char* url) {
    CURL *curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    if(res == CURLE_OK) {
        return 1;
    }
    return 0;
}

void* monitor_website(void* arg) {
    char* url = (char*)arg;
    while(1) {
        sleep(INTERVAL);
        if(!is_website_up(url)) {
            printf("Website %s is down!\n", url);
        }
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if(argc < 2) {
        printf("Usage: %s <website_url>\n", argv[0]);
        return 1;
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, monitor_website, argv[1]);

    while(1) {
        sleep(1);
    }

    return 0;
}