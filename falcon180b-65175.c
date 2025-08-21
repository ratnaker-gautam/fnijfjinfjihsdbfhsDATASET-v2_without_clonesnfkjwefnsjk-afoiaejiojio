//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_REQUESTS 10

struct request {
    char *url;
    void (*callback)(char *response);
};

void handle_response(char *response) {
    printf("Response: %s\n", response);
}

void *make_request(void *arg) {
    struct request *req = arg;
    CURL *curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, req->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, handle_response);
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    return NULL;
}

int main() {
    pthread_t threads[MAX_REQUESTS];
    struct request requests[MAX_REQUESTS];
    int i;

    requests[0].url = "http://example.com";
    requests[0].callback = handle_response;

    requests[1].url = "http://example.org";
    requests[1].callback = handle_response;

    for (i = 0; i < MAX_REQUESTS; i++) {
        pthread_create(&threads[i], NULL, make_request, requests + i);
    }

    for (i = 0; i < MAX_REQUESTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}