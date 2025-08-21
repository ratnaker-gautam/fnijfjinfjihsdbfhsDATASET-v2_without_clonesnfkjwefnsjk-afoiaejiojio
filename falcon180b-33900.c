//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/time.h>
#include <time.h>

#define TIMEOUT 10L
#define INTERVAL 60L

struct url_data {
    char *url;
    char *name;
};

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    return size * nmemb;
}

int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if (response_code == 200) {
                printf("%s is up\n", url);
            } else {
                printf("%s is down (response code %ld)\n", url, response_code);
            }
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}

int main() {
    struct url_data urls[] = {
        {"https://example.com", "Example"},
        {"https://google.com", "Google"},
        {"https://yahoo.com", "Yahoo"}
    };

    int num_urls = sizeof(urls) / sizeof(struct url_data);

    while (1) {
        for (int i = 0; i < num_urls; i++) {
            check_url(urls[i].url);
            sleep(INTERVAL);
        }
    }

    return 0;
}