//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct http_request {
    char *method;
    char *url;
    struct curl_slist *headers;
    char *body;
};

size_t write_callback(void *data, size_t size, size_t nmemb, void *userp) {
    char *buffer = (char *) malloc((size * nmemb) + 1);
    memcpy(buffer, data, size * nmemb);
    buffer[size * nmemb] = '\0';
    printf("%s", buffer);
    free(buffer);
    return size * nmemb;
}

int main(int argc, char *argv[]) {
    CURL *curl;
    CURLcode res;
    struct http_request request;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        request.method = "GET";
        request.url = "http://example.com";
        request.headers = NULL;
        request.body = NULL;

        curl_easy_setopt(curl, CURLOPT_URL, request.url);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, request.method);

        if (request.headers) {
            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, request.headers);
        }

        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            printf("Operation completed\n");
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}