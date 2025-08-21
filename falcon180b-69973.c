//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include <time.h>

#define URL "https://example.com"
#define INTERVAL 60 // seconds

struct Response {
    char* data;
    size_t data_size;
};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    struct Response* response = (struct Response*)userp;
    size_t new_size = size * nmemb;
    response->data = realloc(response->data, response->data_size + new_size + 1);
    if (response->data == NULL) {
        fprintf(stderr, "realloc failed\n");
        exit(1);
    }
    memcpy(&response->data[response->data_size], contents, new_size);
    response->data_size += new_size;
    response->data[response->data_size] = '\0';
    return new_size;
}

int main() {
    CURL* curl;
    CURLcode res;
    struct Response response;
    response.data = NULL;
    response.data_size = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl == NULL) {
        fprintf(stderr, "curl_easy_init failed\n");
        exit(1);
    }

    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    while (1) {
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform failed: %s\n",
                    curl_easy_strerror(res));
            exit(1);
        }

        if (response.data_size == 0) {
            fprintf(stdout, "Website is down\n");
        } else {
            fprintf(stdout, "Website is up\n");
        }

        free(response.data);
        response.data = NULL;
        response.data_size = 0;

        sleep(INTERVAL);
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 0;
}