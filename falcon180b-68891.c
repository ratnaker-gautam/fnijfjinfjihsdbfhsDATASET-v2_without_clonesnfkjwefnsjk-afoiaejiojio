//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/time.h>
#include <time.h>

#define MAX_URL_LEN 256
#define MAX_RESPONSE_LEN 1024

struct {
    char *url;
    char *response;
    time_t last_check;
} website;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    website.response = realloc(website.response, website.response? strlen(website.response) + size * nmemb + 1 : size * nmemb + 1);
    if (website.response == NULL) {
        fprintf(stderr, "Realloc failed\n");
        exit(1);
    }

    strncat(website.response, (char*)contents, size * nmemb);
    return size * nmemb;
}

int main() {
    CURL *curl;
    CURLcode res;

    // Initialize cURL
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        // Set cURL options
        curl_easy_setopt(curl, CURLOPT_URL, website.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &website);

        // Perform request
        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "cURL failed: %s\n", curl_easy_strerror(res));
        } else {
            website.last_check = time(NULL);
            printf("Website is up\n");
        }

        // Cleanup cURL
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "cURL initialization failed\n");
    }

    curl_global_cleanup();
    return 0;
}