//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    FILE *fp = userp;
    size_t realsize = size * nmemb;
    if (fwrite(contents, size, realsize, fp) != realsize) {
        fprintf(stderr, "Error writing to file\n");
        return 0;
    }
    return realsize;
}

int main(int argc, char *argv[]) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *headers = NULL;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <URL> <OUTPUT_FILE>\n", argv[0]);
        return 1;
    }

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, argv[2]);

        headers = curl_slist_append(headers, "User-Agent: MyHTTPClient/1.0");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            return 1;
        }

        long http_code;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        printf("HTTP Response Code: %ld\n", http_code);

        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
    } else {
        fprintf(stderr, "Error initializing libcurl\n");
        return 1;
    }

    return 0;
}