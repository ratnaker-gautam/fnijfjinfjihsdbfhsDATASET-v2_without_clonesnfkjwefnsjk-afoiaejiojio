//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URL_LEN 512
#define MAX_RESPONSE_LEN 2048
#define CHECK_INTERVAL 60 // in seconds
#define TIMEOUT 10 // in seconds

void log_message(const char* message) {
    time_t now = time(NULL);
    char timestamp[26];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    printf("%s %s\n", timestamp, message);
}

size_t write_data(void* buffer, size_t size, size_t nmemb, void* userp) {
    char* data = (char*)buffer;
    size_t len = size * nmemb;
    log_message(data);
    return len;
}

int main() {
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        char url[MAX_URL_LEN] = {0};
        strncpy(url, "https://example.com", MAX_URL_LEN - 1);

        res = curl_easy_setopt(curl, CURLOPT_URL, url);
        if (res!= CURLE_OK) {
            log_message("Failed to set URL");
            curl_easy_cleanup(curl);
            return 1;
        }

        res = curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        if (res!= CURLE_OK) {
            log_message("Failed to set write function");
            curl_easy_cleanup(curl);
            return 1;
        }

        res = curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        if (res!= CURLE_OK) {
            log_message("Failed to set timeout");
            curl_easy_cleanup(curl);
            return 1;
        }

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            log_message("Failed to perform request");
            curl_easy_cleanup(curl);
            return 1;
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}