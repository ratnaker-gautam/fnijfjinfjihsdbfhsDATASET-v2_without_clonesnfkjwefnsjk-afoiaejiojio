//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LENGTH 1024
#define MAX_RESPONSE_LENGTH 1024

typedef struct {
    char *url;
    char *response;
    int response_code;
} http_request_t;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    http_request_t *request = (http_request_t *)userp;
    size_t realsize = size * nmemb;
    if (request->response == NULL) {
        request->response = malloc(realsize + 1);
        if (request->response == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(1);
        }
        memset(request->response, 0, realsize + 1);
    } else {
        request->response = realloc(request->response, strlen(request->response) + realsize + 1);
        if (request->response == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(1);
        }
    }
    memcpy(&request->response[strlen(request->response)], contents, realsize);
    return realsize;
}

int main(int argc, char *argv[])
{
    CURL *curl;
    CURLcode res;
    http_request_t request;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    request.url = argv[1];
    request.response = NULL;
    request.response_code = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, request.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &request);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return 1;
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    printf("Response code: %d\n", request.response_code);
    printf("Response:\n%s\n", request.response);

    free(request.response);
    return 0;
}