//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: active
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

// Custom data structure to store the response
typedef struct {
    char *data;
    size_t size;
} ResponseData;

// Write callback function for curl
size_t write_callback(void *buffer, size_t size, size_t nmemb, void *userp) {
    ResponseData *response = (ResponseData *)userp;

    // Calculate the total size of the data
    size_t total_size = size * nmemb;

    // Reallocate the buffer if necessary
    response->data = realloc(response->data, response->size + total_size + 1);

    // Append the new data to the buffer
    memcpy(response->data + response->size, buffer, total_size);

    // Update the size of the buffer
    response->size += total_size;

    // Add a null-terminator to the end of the buffer
    response->data[response->size] = '\0';

    return total_size;
}

int main() {
    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_ALL);

    // Create a new CURL handle
    CURL *curl = curl_easy_init();

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, "https://example.com");

    // Set the write callback function
    ResponseData response = {NULL, 0};
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

    // Set the write callback user data
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&response);

    // Perform the HTTP request
    CURLcode res = curl_easy_perform(curl);

    // Check for errors
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
        return EXIT_FAILURE;
    }

    // Print the response
    printf("%s", response.data);

    // Cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    // Free the response data
    free(response.data);

    return EXIT_SUCCESS;
}