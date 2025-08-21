//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <stdbool.h>

#define BUFF_SIZE 1024

// global curl handle
CURL *curl_handle;
// global response buffer
char response[BUFF_SIZE];

bool send_request(char *url) {
    // initialize curl
    curl_handle = curl_easy_init();
    if (!curl_handle) {
        perror("curl_easy_init");
        return false;
    }

    // set URL
    curl_easy_setopt(curl_handle, CURLOPT_URL, url);
    // disable SSL verification
    curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L);
    // set response buffer
    curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response);
    // set buffer size
    curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, sizeof(char));
    // set timeout
    curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, 5L);

    // perform request
    CURLcode res = curl_easy_perform(curl_handle);
    if (res != CURLE_OK) {
        perror("curl_easy_perform");
        curl_easy_cleanup(curl_handle);
        return false;
    }

    // get response code
    long response_code;
    curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &response_code);

    // cleanup curl
    curl_easy_cleanup(curl_handle);

    // check response code
    return (response_code == 200L);
}

int main(void) {
    // set website URL
    char *url = "https://example.com";

    // send request
    bool is_up = send_request(url);

    // print result
    if (is_up) {
        printf("The website is up!\n");
    } else {
        printf("The website is down!\n");
    }

    return 0;
}