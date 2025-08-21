//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <curl/curl.h>

struct website {
    char *url;
    int status;
};

int check_website(struct website *website) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if (curl == NULL) {
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, website->url);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        return -1;
    }

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &website->status);

    curl_easy_cleanup(curl);

    return website->status;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <url>\n", argv[0]);
        return -1;
    }

    struct website website;
    website.url = argv[1];

    int status = check_website(&website);
    if (status == -1) {
        printf("Error checking website\n");
        return -1;
    }

    printf("Website %s is %s\n", website.url, status == 200 ? "up" : "down");

    return 0;
}