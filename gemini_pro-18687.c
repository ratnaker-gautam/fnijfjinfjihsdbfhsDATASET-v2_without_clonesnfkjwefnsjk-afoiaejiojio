//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include <curl/curl.h>

#define URL "http://example.com"

// Ephemeral struct to hold the response data
typedef struct {
    char *data;
    size_t size;
} ResponseData;

// Write callback function to handle the response data
static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    ResponseData *resp = (ResponseData *)userp;

    // Reallocate memory to hold the new data
    resp->data = realloc(resp->data, resp->size + size * nmemb + 1);
    if (!resp->data) {
        return 0;
    }

    // Copy the new data into the buffer
    memcpy(resp->data + resp->size, contents, size * nmemb);
    resp->size += size * nmemb;

    // Add a null-terminator to the end of the string
    resp->data[resp->size] = '\0';

    return size * nmemb;
}

int main(void) {
    CURL *curl;
    CURLcode res;

    // Initialize the ephemeral struct to hold the response data
    ResponseData resp = {NULL, 0};

    // Initialize the CURL library
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return EXIT_FAILURE;
    }

    // Set the URL to retrieve
    curl_easy_setopt(curl, CURLOPT_URL, URL);

    // Set the write callback function to handle the response data
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &resp);

    // Perform the request
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        return EXIT_FAILURE;
    }

    // Print the response data
    printf("%s\n", resp.data);

    // Cleanup the CURL library
    curl_easy_cleanup(curl);

    // Free the memory allocated for the response data
    free(resp.data);

    return EXIT_SUCCESS;
}