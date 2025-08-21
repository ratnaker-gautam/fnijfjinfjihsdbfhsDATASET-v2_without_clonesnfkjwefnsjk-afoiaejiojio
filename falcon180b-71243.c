//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/time.h>
#include <time.h>

#define MAX_URL_LEN 2048
#define MAX_RESPONSE_LEN 8192

struct url_data {
    char *url;
    char *last_response;
    time_t last_check;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    struct url_data *data = (struct url_data *)userp;
    if (data->last_response == NULL) {
        data->last_response = malloc(MAX_RESPONSE_LEN);
        memset(data->last_response, 0, MAX_RESPONSE_LEN);
    }
    strncat(data->last_response, (char *)contents, size * nmemb);
    return size * nmemb;
}

int main() {
    CURL *curl;
    FILE *fp;
    char buffer[MAX_URL_LEN];
    struct url_data urls[10];
    int num_urls = 0;
    time_t current_time;

    // Initialize libcurl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    // Open log file
    fp = fopen("website_uptime.log", "a+");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    // Read existing URLs from log file
    while (fgets(buffer, MAX_URL_LEN, fp)!= NULL) {
        if (num_urls >= 10) {
            printf("Error: Maximum number of URLs reached.\n");
            break;
        }
        urls[num_urls].url = strdup(buffer);
        num_urls++;
    }
    fclose(fp);

    // Check each URL
    while (1) {
        current_time = time(NULL);
        for (int i = 0; i < num_urls; i++) {
            if (difftime(current_time, urls[i].last_check) >= 300) { // Check every 5 minutes
                urls[i].last_check = current_time;
                curl_easy_setopt(curl, CURLOPT_URL, urls[i].url);
                curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
                curl_easy_setopt(curl, CURLOPT_WRITEDATA, &urls[i]);
                curl_easy_perform(curl);
            }
        }
        sleep(300); // Sleep for 5 minutes
    }

    // Clean up
    for (int i = 0; i < num_urls; i++) {
        free(urls[i].url);
        free(urls[i].last_response);
    }
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    fclose(fp);

    return 0;
}