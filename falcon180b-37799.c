//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <curl/curl.h>

#define WEBSITE_URL "https://www.example.com"
#define CHECK_INTERVAL 60 // seconds

// Function to check if website is up
size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    return size * nmemb;
}

int website_up(char *url) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            printf("Website is up.\n");
            return 1;
        } else {
            printf("Website is down.\n");
            return 0;
        }
    } else {
        printf("Error initializing curl.\n");
        return -1;
    }
}

int main() {
    while (1) {
        if (website_up(WEBSITE_URL)) {
            printf("Website is up.\n");
        } else {
            printf("Website is down.\n");
        }
        sleep(CHECK_INTERVAL);
    }
    return 0;
}