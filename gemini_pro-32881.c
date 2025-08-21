//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

typedef struct {
    char *data;
    size_t size;
} response_t;

static size_t write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
    response_t *res = (response_t *)stream;
    size_t new_size = res->size + size * nmemb;
    res->data = realloc(res->data, new_size + 1);
    if(res->data == NULL) {
        fprintf(stderr, "realloc() failed\n");
        return 0;
    }
    memcpy(res->data + res->size, ptr, size * nmemb);
    res->size = new_size;
    res->data[res->size] = '\0';
    return size * nmemb;
}

int main(int argc, char *argv[]) {
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        return 1;
    }

    CURL *curl = curl_easy_init();
    if(curl == NULL) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 1;
    }

    response_t response = { NULL, 0 };

    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1);

    CURLcode res = curl_easy_perform(curl);
    if(res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return 1;
    }

    curl_easy_cleanup(curl);

    printf("%s", response.data);
    free(response.data);

    return 0;
}