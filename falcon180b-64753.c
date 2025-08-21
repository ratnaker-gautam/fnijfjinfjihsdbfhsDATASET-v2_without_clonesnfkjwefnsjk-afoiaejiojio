//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define INTERVAL_SEC 1
#define INTERVAL_USEC 0

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    char *data = (char*) contents;
    return realsize;
}

void speed_test(char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;
    double speed;
    curl_off_t download_size = 0;
    char effective_url[1024];
    struct curl_slist *headers = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        sprintf(effective_url, "%s?test=1", url);
        headers = curl_slist_append(headers, "Range: bytes=0-");
        curl_easy_setopt(curl, CURLOPT_URL, effective_url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "HEAD");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &download_size);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        response_code = 0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

        if (response_code == 206) {
            curl_off_t total_size = 0;
            curl_easy_getinfo(curl, CURLINFO_CONTENT_LENGTH_DOWNLOAD, &total_size);

            speed = (double) download_size / INTERVAL_SEC;
            printf("Download speed: %.2f KB/s\n", speed);
        } else {
            printf("Invalid response code: %ld\n", response_code);
        }

        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
    }

    curl_global_cleanup();
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    char *url = argv[1];
    speed_test(url);

    return 0;
}