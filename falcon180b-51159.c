//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 1024
#define MAX_RESPONSE_LEN 1024

typedef struct {
    char *url;
    char *response;
    struct curl_slist *headers;
    int status_code;
} response_t;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    char *response = (char *)userp;
    size_t response_size = strlen(response);

    memcpy(response + response_size, contents, size * nmemb);
    response_size += size * nmemb;
    response[response_size] = '\0';

    return size * nmemb;
}

int main() {
    CURL *curl;
    CURLcode res;
    char url[MAX_URL_LEN];
    response_t response;

    memset(&response, 0, sizeof(response_t));

    printf("Enter URL: ");
    fgets(url, MAX_URL_LEN, stdin);

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        response.url = strdup(url);
        response.response = malloc(MAX_RESPONSE_LEN);

        curl_easy_setopt(curl, CURLOPT_URL, response.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response.response);

        res = curl_easy_perform(curl);

        if (res == CURLE_OK) {
            long http_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            response.status_code = http_code;
        } else {
            printf("curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    printf("URL: %s\n", response.url);
    printf("Response: %s\n", response.response);
    printf("Status Code: %d\n", response.status_code);

    free(response.url);
    free(response.response);

    return 0;
}