//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LENGTH 1024
#define MAX_RESPONSE_LENGTH 1024 * 10

typedef struct {
    char *url;
    char *response;
    int response_code;
} WebsiteStatus;

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    WebsiteStatus *website_status = (WebsiteStatus *)userp;
    size_t realsize = size * nmemb;
    website_status->response = realloc(website_status->response, website_status->response_code + realsize + 1);
    if (website_status->response == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    memcpy(&(website_status->response[website_status->response_code]), contents, realsize);
    website_status->response_code += realsize;
    website_status->response[website_status->response_code] = '\0';
    return realsize;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        exit(1);
    }

    CURL *curl;
    CURLcode res;
    WebsiteStatus website_status;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        website_status.url = argv[1];
        website_status.response = malloc(MAX_RESPONSE_LENGTH);
        website_status.response_code = 0;

        curl_easy_setopt(curl, CURLOPT_URL, website_status.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &website_status);

        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            printf("curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Response code: %d\n", website_status.response_code);
            printf("Response:\n%s\n", website_status.response);
        }

        curl_easy_cleanup(curl);
        free(website_status.response);
    }

    curl_global_cleanup();
    return 0;
}