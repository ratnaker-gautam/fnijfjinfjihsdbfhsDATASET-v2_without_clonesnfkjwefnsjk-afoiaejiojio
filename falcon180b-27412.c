//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LENGTH 1024
#define MAX_RESPONSE_LENGTH 1024

typedef struct {
    char *url;
    char *response;
    time_t last_check;
} website_t;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <url>\n", argv[0]);
        return 1;
    }

    website_t website;
    website.url = argv[1];
    website.last_check = 0;

    while (1) {
        time_t current_time = time(NULL);
        if (current_time - website.last_check > 60) { // Check every minute
            check_website(&website);
        }
        sleep(60);
    }

    return 0;
}

size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    website_t *website = (website_t *)userp;

    if (website->response == NULL) {
        website->response = malloc(size * nmemb);
        if (website->response == NULL) {
            printf("Error: Failed to allocate memory for response\n");
            return 0;
        }
    } else {
        website->response = realloc(website->response, strlen(website->response) + size * nmemb);
        if (website->response == NULL) {
            printf("Error: Failed to reallocate memory for response\n");
            return 0;
        }
    }

    strncat(website->response, (char *)ptr, size * nmemb);
    return size * nmemb;
}

void check_website(website_t *website) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, website);

        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            printf("Error: Failed to check website (%s)\n", website->url);
        } else {
            printf("Website %s is up\n", website->url);
        }

        curl_easy_cleanup(curl);
    }
}