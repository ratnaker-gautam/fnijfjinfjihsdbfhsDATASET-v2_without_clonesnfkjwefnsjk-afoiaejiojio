//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_SIZE 1024

struct url_data {
    char *url;
    double speed;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((struct url_data *)userp)->speed = size * nmemb;
    return size * nmemb;
}

int main(int argc, char *argv[])
{
    CURL *curl;
    CURLcode res;
    struct url_data data;

    if(argc!= 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    data.url = argv[1];
    data.speed = 0.0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, data.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            printf("curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            printf("Download speed: %.2f bytes/sec\n", data.speed);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}