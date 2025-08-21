//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include <time.h>

#define MAX_URL_LEN 512
#define MAX_RESPONSE_LEN 1024
#define CHECK_INTERVAL_SEC 60

struct url_info {
    char *url;
    int response_code;
    time_t last_checked;
};

void init_curl() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    char *data = (char *)ptr;
    size_t len = size * nmemb;
    struct url_info *info = (struct url_info *)userp;

    if (info->response_code == 200) {
        printf("URL %s is up.\n", info->url);
    } else {
        printf("URL %s is down (response code %d).\n", info->url, info->response_code);
    }

    return len;
}

int main() {
    CURL *curl;
    CURLcode res;
    struct url_info urls[] = {{"https://www.google.com", 0, 0}};
    int num_urls = sizeof(urls) / sizeof(struct url_info);

    init_curl();

    while (1) {
        time_t current_time = time(NULL);

        for (int i = 0; i < num_urls; i++) {
            if (difftime(current_time, urls[i].last_checked) >= CHECK_INTERVAL_SEC) {
                curl = curl_easy_init();

                if (curl) {
                    curl_easy_setopt(curl, CURLOPT_URL, urls[i].url);
                    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
                    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &urls[i]);

                    res = curl_easy_perform(curl);
                    if (res!= CURLE_OK) {
                        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                                curl_easy_strerror(res));
                    }

                    curl_easy_cleanup(curl);
                }

                urls[i].last_checked = current_time;
            }
        }

        sleep(CHECK_INTERVAL_SEC);
    }

    curl_global_cleanup();

    return 0;
}