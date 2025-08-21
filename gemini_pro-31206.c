//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// custom enum to represent the status of a website
typedef enum website_status {
    UP,
    DOWN,
    ERROR
} website_status;

// this function performs a GET request to the specified URL and returns the HTTP response code
int get_http_response_code(const char *url) {
    CURL *curl;
    CURLcode res;
    long http_response_code;

    curl = curl_easy_init();
    if (!curl) {
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        return -1;
    }

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_response_code);
    curl_easy_cleanup(curl);

    return http_response_code;
}

// this function checks the uptime of a website and returns its status
website_status check_website_uptime(const char *url) {
    int http_response_code = get_http_response_code(url);

    if (http_response_code == -1) {
        return ERROR;
    } else if (http_response_code == 200) {
        return UP;
    } else {
        return DOWN;
    }
}

// this function prints the status of a website to the console
void print_website_status(const char *url, website_status status) {
    switch (status) {
        case UP:
            printf("%s is up and running!\n", url);
            break;
        case DOWN:
            printf("%s is down! Better check it out.\n", url);
            break;
        case ERROR:
            printf("There was an error checking the status of %s.\n", url);
            break;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    website_status status = check_website_uptime(argv[1]);
    print_website_status(argv[1], status);

    return 0;
}