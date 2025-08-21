//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: safe
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom data structure to hold HTTP response information
typedef struct {
    char *data;
    size_t size;
} HTTPResponse;

// Callback function for CURLOPT_WRITEFUNCTION
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    HTTPResponse *response = (HTTPResponse *)userdata;
    size_t total_size = size * nmemb;

    // Reallocate memory for the response data if necessary
    response->data = realloc(response->data, response->size + total_size + 1);
    if (response->data == NULL) {
        return 0;
    }

    // Copy the received data into the response buffer
    memcpy(response->data + response->size, ptr, total_size);
    response->size += total_size;

    // Terminate the string with a null character
    response->data[response->size] = '\0';

    return total_size;
}

int main(int argc, char **argv) {
    // Check command-line arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    // Initialize the curl session
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 1;
    }

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Create a custom HTTP response structure
    HTTPResponse response = {0};

    // Set the write callback function
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

    // Set the user data pointer to the response structure
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // Send the HTTP request
    CURLcode result = curl_easy_perform(curl);

    // Check for errors
    if (result != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(result));
        curl_easy_cleanup(curl);
        free(response.data);
        return 1;
    }

    // Get the HTTP response code
    long response_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Print the response code and data
    printf("HTTP response code: %ld\n", response_code);
    printf("HTTP response data:\n%s\n", response.data);

    // Cleanup the curl session
    curl_easy_cleanup(curl);

    // Free the allocated memory
    free(response.data);

    return 0;
}