//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <math.h>

#define MAX_URL_SIZE 1024
#define MAX_DATA_SIZE 1024 * 1024 * 10

typedef struct {
    char *url;
    char *data;
    size_t size;
} DownloadData;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    DownloadData *data = (DownloadData *)userp;
    size_t realsize = size * nmemb;
    if (data->size + realsize > MAX_DATA_SIZE) {
        realsize = MAX_DATA_SIZE - data->size;
    }
    memcpy(data->data + data->size, contents, realsize);
    data->size += realsize;
    return realsize;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;
    DownloadData data;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        data.url = argv[1];
        data.data = malloc(MAX_DATA_SIZE);
        data.size = 0;

        curl_easy_setopt(curl, CURLOPT_URL, data.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            printf("Downloaded %zu bytes from %s\n", data.size, data.url);
        }

        curl_easy_cleanup(curl);
        free(data.data);
    }

    curl_global_cleanup();
    return 0;
}