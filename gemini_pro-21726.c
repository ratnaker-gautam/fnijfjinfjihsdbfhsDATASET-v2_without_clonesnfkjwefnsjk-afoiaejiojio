//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Our custom data structure to hold the response body
struct response_body {
    char *data;
    size_t size;
};

// This function is called by libcurl for each chunk of data received
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *stream)
{
    struct response_body *response = (struct response_body *)stream;

    // Calculate the new size of the buffer
    size_t new_size = response->size + (size * nmemb);

    // Reallocate the buffer to the new size
    response->data = realloc(response->data, new_size + 1);
    if (response->data == NULL) {
        return 0;
    }

    // Copy the new data into the buffer
    memcpy(response->data + response->size, ptr, size * nmemb);

    // Update the size of the buffer
    response->size = new_size;

    // Always return the number of bytes received
    return size * nmemb;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize libcurl
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error initializing libcurl\n");
        return EXIT_FAILURE;
    }

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the write callback to our custom function
    struct response_body response = { NULL, 0 };
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Error performing request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    // Get the HTTP response code
    long response_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Print the response body
    if (response_code == 200) {
        printf("Response body:\n%s\n", response.data);
    } else {
        fprintf(stderr, "Error: HTTP response code %ld\n", response_code);
    }

    // Cleanup libcurl
    curl_easy_cleanup(curl);

    // Free the response body
    free(response.data);

    return EXIT_SUCCESS;
}