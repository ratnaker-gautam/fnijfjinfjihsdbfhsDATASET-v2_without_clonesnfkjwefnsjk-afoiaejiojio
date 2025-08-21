//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

typedef struct {
    char *buffer;
    size_t size;
} response_buffer;

static size_t write_response(void *contents, size_t size, size_t nmemb, void *userp) {
    response_buffer *resp = (response_buffer *)userp;
    size_t realsize = size * nmemb;

    resp->buffer = realloc(resp->buffer, resp->size + realsize + 1);
    if (resp->buffer == NULL) {
        /* out of memory! */ 
        printf("not enough memory (realloc returned NULL)\n");
        return 0;
    }

    memcpy(&(resp->buffer[resp->size]), contents, realsize);
    resp->size += realsize;
    resp->buffer[resp->size] = 0;

    return realsize;
}

int main(int argc, char *argv[]) {
    CURL *curl;
    CURLcode res;
    response_buffer resp = {NULL, 0};

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, "https://www.example.com");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_response);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &resp);

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            return 1;
        }

        printf("%s\n", resp.buffer);
        free(resp.buffer);

        curl_easy_cleanup(curl);
        return 0;
    }
    else {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 1;
    }
}