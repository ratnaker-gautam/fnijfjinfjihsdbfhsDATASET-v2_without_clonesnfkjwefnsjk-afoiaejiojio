//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_SIZE 2048
#define MAX_RESPONSE_SIZE 4096

typedef struct {
    char *url;
    char *method;
    char *headers;
    char *post_data;
} Request;

typedef struct {
    char *url;
    int response_code;
    char *response_headers;
    char *response_body;
} Response;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    Response *response = (Response *)userp;
    if (response->response_body == NULL) {
        response->response_body = malloc(size * nmemb);
        response->response_body[0] = '\0';
    } else {
        response->response_body = realloc(response->response_body, strlen(response->response_body) + size * nmemb);
    }
    strncat(response->response_body, (char *)contents, size * nmemb);
    return size * nmemb;
}

void DebugCallback(CURL *curl, curl_infotype type, char *data, size_t size, void *userp)
{
    if (type == CURLINFO_TEXT) {
        fprintf(stderr, "DEBUG: %s\n", data);
    }
}

int main(int argc, char *argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <method> <url> [headers] [post_data]\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;
    Request request;
    Response response;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        request.url = argv[2];
        request.method = argv[1];

        if (argc > 3) {
            request.headers = argv[3];
        } else {
            request.headers = NULL;
        }

        if (argc > 4) {
            request.post_data = argv[4];
        } else {
            request.post_data = NULL;
        }

        curl_easy_setopt(curl, CURLOPT_URL, request.url);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, request.method);

        if (request.headers!= NULL) {
            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, request.headers);
        }

        if (request.post_data!= NULL) {
            curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request.post_data);
        }

        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_DEBUGFUNCTION, DebugCallback);
        curl_easy_setopt(curl, CURLOPT_DEBUGDATA, stderr);

        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Response:\n");
            printf("Status Code: %d\n", response.response_code);
            printf("Headers:\n%s\n", response.response_headers);
            printf("Body:\n%s\n", response.response_body);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}