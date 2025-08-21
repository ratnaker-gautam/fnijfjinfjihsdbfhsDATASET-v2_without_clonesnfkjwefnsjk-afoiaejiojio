//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

typedef struct {
    char *url;
    time_t last_check;
} website_t;

void check_website(website_t *website) {
    CURL *curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

int main() {
    website_t websites[] = {
        {"https://example.com", 0},
        {"https://www.google.com", 0}
    };
    int num_websites = sizeof(websites) / sizeof(website_t);
    time_t current_time;
    int i;

    srand(time(NULL));
    for(i = 0; i < num_websites; i++) {
        websites[i].last_check = rand() % 3600; // random last check time between 0 and 1 hour ago
    }

    while(1) {
        time(&current_time);
        for(i = 0; i < num_websites; i++) {
            if(difftime(current_time, websites[i].last_check) >= 300) { // check every 5 minutes
                check_website(&websites[i]);
                websites[i].last_check = current_time;
            }
        }
        sleep(300); // sleep for 5 minutes
    }

    return 0;
}