//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct website_info {
    char *url;
    int timeout;
    char *expected_response_code;
};

size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    char *buffer = (char *) malloc(size * nmemb);
    memcpy(buffer, ptr, size * nmemb);
    printf("%s", buffer);
    return size * nmemb;
}

int check_response_code(char *response, char *expected_response_code) {
    char *token = strtok(response, " ");
    while (token!= NULL) {
        if (strcmp(token, expected_response_code) == 0) {
            return 1;
        }
        token = strtok(NULL, " ");
    }
    return 0;
}

int main() {
    struct website_info website_list[] = {
        {"https://www.google.com", 5, "200"},
        {"https://www.facebook.com", 5, "200"},
        {"https://www.twitter.com", 5, "200"},
        {"https://www.instagram.com", 5, "200"}
    };

    int num_websites = sizeof(website_list) / sizeof(struct website_info);
    for (int i = 0; i < num_websites; i++) {
        CURL *curl;
        CURLcode res;
        char *response;
        curl_global_init(CURL_GLOBAL_DEFAULT);
        curl = curl_easy_init();
        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, website_list[i].url);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, website_list[i].timeout);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
            res = curl_easy_perform(curl);
            if (res!= CURLE_OK) {
                printf("Error: %s\n", curl_easy_strerror(res));
            }
            curl_easy_cleanup(curl);
        }
        response = malloc(1024);
        if (response!= NULL) {
            if (check_response_code(response, website_list[i].expected_response_code)) {
                printf("Website %s is up and running.\n", website_list[i].url);
            } else {
                printf("Website %s is down.\n", website_list[i].url);
            }
        }
        free(response);
        curl_global_cleanup();
    }
    return 0;
}