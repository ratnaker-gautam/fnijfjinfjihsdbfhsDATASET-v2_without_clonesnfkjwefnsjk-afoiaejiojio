//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define MAX_THREADS 10
#define TIMEOUT 10

struct website {
    char *url;
    char *name;
};

void *monitor_website(void *arg) {
    struct website *website = arg;
    CURL *curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            fprintf(stderr, "Failed to access %s\n", website->name);
        }

        curl_easy_cleanup(curl);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    struct website websites[] = {
        {"https://www.google.com", "Google"},
        {"https://www.yahoo.com", "Yahoo"},
        {"https://www.bing.com", "Bing"}
    };

    for(i=0; i<sizeof(websites)/sizeof(struct website); i++) {
        pthread_create(&threads[i], NULL, monitor_website, &websites[i]);
    }

    for(i=0; i<sizeof(websites)/sizeof(struct website); i++) {
        pthread_join(threads[i], NULL);
    }

    curl_global_cleanup();
    return 0;
}