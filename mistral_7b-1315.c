//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    printf("Received %d bytes of response:\n", (int)realsize);
    fwrite(contents, size, realsize, stdout);
    return realsize;
}

int main(void) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        struct curl_slist *headers = NULL;

        if(curl) {
            curl_easy_setopt(curl, CURLOPT_URL, "https://example.com");
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

            // Set headers if needed
            headers = curl_slist_append(headers, "User-Agent: My Grateful HTTP Client");
            headers = curl_slist_append(headers, "Accept: text/plain");

            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

            res = curl_easy_perform(curl);

            if(res != CURLE_OK) {
                fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            }

            // Always cleanup
            curl_easy_cleanup(curl);

            // Free headers list
            curl_slist_free_all(headers);
        }
    }

    return 0;
}