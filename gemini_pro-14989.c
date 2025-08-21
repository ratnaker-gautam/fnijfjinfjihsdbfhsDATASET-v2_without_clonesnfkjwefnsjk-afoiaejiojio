//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: sophisticated
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *data;
    size_t size;
} Response;

// callback function to process response
size_t write_data(void *ptr, size_t size, size_t nmemb, Response *resp) {
    size_t elemsize = size * nmemb;
    void *newptr = realloc(resp->data, resp->size + elemsize + 1);
    if (!newptr) {
        free(resp->data);
        resp->data = NULL;
        return 0;
    }
    resp->data = newptr;
    memcpy(resp->data + resp->size, ptr, elemsize);
    resp->size += size * nmemb;
    resp->data[resp->size] = '\0';
    return size * nmemb;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Failed to initialize CURL\n");
        return 1;
    }

    Response response = {0};

    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Failed to perform request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        free(response.data);
        return 1;
    }

    printf("Response:\n%s\n", response.data);

    free(response.data);
    curl_easy_cleanup(curl);

    return 0;
}