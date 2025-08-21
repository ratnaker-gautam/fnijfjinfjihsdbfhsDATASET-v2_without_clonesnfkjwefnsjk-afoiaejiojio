//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <curl/curl.h>

struct website_info {
    char *url;
    char *name;
    int port;
    char *ip_address;
};

struct website_info websites[] = {
    {"https://www.google.com", "Google", 443, "216.58.194.174"},
    {"https://www.yahoo.com", "Yahoo", 443, "98.139.183.24"},
    {"https://www.bing.com", "Bing", 443, "13.107.21.200"}
};

size_t write_callback(void *buffer, size_t size, size_t nmemb, void *userp) {
    return size * nmemb;
}

int is_website_up(struct website_info website) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5);
        res = curl_easy_perform(curl);

        if (res == CURLE_OK) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void check_websites() {
    for (int i = 0; i < sizeof(websites) / sizeof(struct website_info); i++) {
        if (is_website_up(websites[i])) {
            printf("Website %s is up.\n", websites[i].name);
        } else {
            printf("Website %s is down.\n", websites[i].name);
        }
    }
}

int main() {
    check_websites();
    return 0;
}