//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>

#define SERVER_URL "http://www.example.com"
#define SLEEP_SEC 30
#define MAX_FAIL 3

int fail_count = 0;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    return size * nmemb;
}

int main() {
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, SERVER_URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK) {
            fail_count++;
            printf("Uptime monitor: FAIL (%d)\n", fail_count);
            if(fail_count >= MAX_FAIL) {
                exit(1);
            }
        } else {
            fail_count = 0;
            printf("Uptime monitor: PASS\n");
        }
        curl_easy_cleanup(curl);
    } else {
        printf("Uptime monitor: FAIL (curl_easy_init)\n");
        exit(1);
    }

    while(1) {
        sleep(SLEEP_SEC);
        main();
    }

    curl_global_cleanup();

    return 0;
}