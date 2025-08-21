//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define MAX_URL_LEN 1024
#define CHECK_INTERVAL_SEC 60

struct url_info {
    char url[MAX_URL_LEN];
    char last_response[1024];
    time_t last_check;
};

void check_url(void *arg) {
    struct url_info *url_info = (struct url_info *) arg;
    CURL *curl;
    CURLcode res;
    char read_buffer[1024];
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        sprintf(url_info->last_response, "Checking %s...", url_info->url);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &url_info->last_response);
            url_info->last_check = time(NULL);
        }
        curl_easy_cleanup(curl);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[10];
    struct url_info urls[10];
    int i, num_urls;
    char input_url[MAX_URL_LEN];

    printf("Enter URLs to monitor (up to 10):\n");
    num_urls = 0;
    while(num_urls < 10 && fgets(input_url, MAX_URL_LEN, stdin)) {
        strtok(input_url, "\n");
        strcpy(urls[num_urls].url, input_url);
        num_urls++;
    }

    for(i = 0; i < num_urls; i++) {
        pthread_create(&threads[i], NULL, check_url, &urls[i]);
    }

    while(1) {
        sleep(CHECK_INTERVAL_SEC);
        printf("\n");
        for(i = 0; i < num_urls; i++) {
            printf("%s - Last response: %s\n", urls[i].url, urls[i].last_response);
        }
    }

    return 0;
}