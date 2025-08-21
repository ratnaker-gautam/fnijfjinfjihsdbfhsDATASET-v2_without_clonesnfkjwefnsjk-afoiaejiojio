//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URL_LEN 1024
#define MAX_RESPONSE_LEN 1024
#define TIMEOUT_SEC 30

typedef struct {
    char url[MAX_URL_LEN];
    char response[MAX_RESPONSE_LEN];
    time_t last_check;
} site_t;

site_t sites[] = {
    {"http://example.com", "", 0},
    {"http://example.org", "", 0},
    {"http://example.net", "", 0}
};

size_t write_response_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    site_t *site = (site_t*)userp;
    if (site->last_check == 0) {
        site->last_check = time(NULL);
    }
    if (size * nmemb > MAX_RESPONSE_LEN) {
        return 0;
    }
    strncat(site->response, (char*)ptr, size * nmemb);
    return size * nmemb;
}

int check_site(site_t *site) {
    CURL *curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_response_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, site);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, TIMEOUT_SEC*1000);
        res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            site->last_check = time(NULL);
            return 1;
        }
    }
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 0;
}

int main() {
    int num_sites = sizeof(sites)/sizeof(site_t);
    int num_down_sites = 0;
    while (1) {
        for (int i = 0; i < num_sites; i++) {
            if (check_site(&sites[i]) == 0) {
                printf("Site %s is down\n", sites[i].url);
                num_down_sites++;
            }
        }
        sleep(60); // check every minute
    }
    return 0;
}