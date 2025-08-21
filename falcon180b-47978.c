//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 512
#define MAX_RESPONSE_LEN 1024

struct url_data {
    char *url;
    int response_code;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((char *)userp)[size * nmemb] = '\0';
    return size * nmemb;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage: %s <url>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();
    if (curl) {
        struct url_data data;
        data.url = argv[1];
        data.response_code = 0;

        curl_easy_setopt(curl, CURLOPT_URL, data.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            printf("curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            printf("Response code: %d\n", data.response_code);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}