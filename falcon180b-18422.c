//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <curl/easy.h>

typedef struct {
    CURL *curl;
    FILE *fp;
    char *buffer;
    size_t buffer_size;
    size_t bytes_read;
} SpeedTestData;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    SpeedTestData *data = (SpeedTestData *)userp;
    size_t realsize = size * nmemb;
    data->bytes_read += realsize;
    if (data->bytes_read < data->buffer_size) {
        memcpy(data->buffer + data->bytes_read, contents, realsize);
    }
    return realsize;
}

int main() {
    CURL *curl;
    CURLcode res;
    SpeedTestData data;
    char *url = "http://speedtest.net/speedtest.php";
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        data.curl = curl;
        data.fp = fopen("speedtest.txt", "wb");
        data.buffer = malloc(1024 * 1024);
        data.buffer_size = 1024 * 1024;
        data.bytes_read = 0;
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data);
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        fclose(data.fp);
        free(data.buffer);
        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }
    return 0;
}