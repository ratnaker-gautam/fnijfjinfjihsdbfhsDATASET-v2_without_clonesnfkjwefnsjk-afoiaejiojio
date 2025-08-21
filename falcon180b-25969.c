//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

struct Response {
    char* body;
    int status_code;
};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    char* buffer = (char*)malloc(size * nmemb);
    memcpy(buffer, contents, size * nmemb);

    struct Response* response = (struct Response*)userp;
    response->body = realloc(response->body, strlen(response->body) + strlen(buffer));
    strcat(response->body, buffer);

    return size * nmemb;
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    CURL* curl = curl_easy_init();
    if (curl == NULL) {
        printf("Error initializing curl\n");
        return 1;
    }

    struct Response response = {0};
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode res = curl_easy_perform(curl);
    if (res!= CURLE_OK) {
        printf("Error performing curl request: %s\n", curl_easy_strerror(res));
        return 1;
    }

    printf("Response:\n");
    printf("Status code: %d\n", response.status_code);
    printf("Body:\n%s", response.body);

    curl_easy_cleanup(curl);
    free(response.body);

    return 0;
}