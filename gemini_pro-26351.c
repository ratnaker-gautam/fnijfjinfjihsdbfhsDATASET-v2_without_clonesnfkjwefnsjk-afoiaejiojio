//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <curl/curl.h>

// Custom data structure to hold the HTTP response
typedef struct {
    char *data;
    size_t size;
} HTTPResponse;

// Write callback function for CURL
size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    HTTPResponse *response = (HTTPResponse *)userp;
    size_t total_size = size * nmemb;

    // Reallocate memory for the response data if needed
    if (response->data == NULL || response->size < total_size) {
        response->data = (char *)realloc(response->data, total_size + 1);
    }

    // Copy the data to the response buffer
    memcpy(response->data + response->size, ptr, total_size);
    response->size += total_size;

    // Null-terminate the data
    response->data[response->size] = '\0';

    return total_size;
}

// Main function
int main(int argc, char **argv) {
    // Initialize the HTTP response object
    HTTPResponse response;
    response.data = NULL;
    response.size = 0;

    // Initialize CURL
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error initializing CURL\n");
        return EXIT_FAILURE;
    }

    // Set the URL to fetch
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the write callback function
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);

    // Set the write callback data object
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // Perform the HTTP request
    CURLcode result = curl_easy_perform(curl);
    if (result != CURLE_OK) {
        fprintf(stderr, "Error performing HTTP request: %s\n", curl_easy_strerror(result));
        return EXIT_FAILURE;
    }

    // Get the HTTP response code
    long http_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

    // Print the HTTP response code and body
    printf("HTTP Code: %ld\n", http_code);
    printf("HTTP Body: %s\n", response.data);

    // Cleanup
    curl_easy_cleanup(curl);
    free(response.data);

    return EXIT_SUCCESS;
}