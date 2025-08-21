//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 1024
#define TIMEOUT 10

typedef struct {
    char *url;
    char *last_response;
} website_t;

size_t write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
    website_t *website = (website_t *)stream;
    size_t realsize = size * nmemb;
    char *data = malloc(realsize + 1);

    if (data == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    memcpy(data, ptr, realsize);
    data[realsize] = '\0';

    if (website->last_response!= NULL) {
        free(website->last_response);
    }

    website->last_response = data;

    return realsize;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;
    website_t website;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl == NULL) {
        printf("Error initializing curl\n");
        return 1;
    }

    website.url = argv[1];
    website.last_response = NULL;

    curl_easy_setopt(curl, CURLOPT_URL, website.url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &website);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);

    res = curl_easy_perform(curl);

    if (res!= CURLE_OK) {
        printf("Error performing request: %s\n", curl_easy_strerror(res));
        return 1;
    }

    printf("Response:\n%s\n", website.last_response);

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}