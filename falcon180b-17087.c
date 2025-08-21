//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URL_LEN 1024
#define MAX_RESPONSE_LEN 10240
#define SLEEP_TIME 60

typedef struct {
    char *url;
    char *response;
    time_t last_check;
} website_t;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <website_url>\n", argv[0]);
        return 1;
    }

    website_t website = {
       .url = argv[1],
       .response = NULL,
       .last_check = 0
    };

    while (1) {
        time_t current_time = time(NULL);
        if (current_time - website.last_check >= SLEEP_TIME) {
            check_website(&website);
        }

        sleep(SLEEP_TIME);
    }

    return 0;
}

size_t write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
    website_t *website = (website_t *) stream;
    if (website->response == NULL) {
        website->response = malloc(size * nmemb);
    } else {
        website->response = realloc(website->response, strlen(website->response) + size * nmemb);
    }

    strncat(website->response, (char *) ptr, size * nmemb);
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
            printf("Failed to check website: %s\n", curl_easy_strerror(res));
        } else {
            printf("Website is up and running!\n");
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}