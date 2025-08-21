//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <curl/curl.h>

#define BUFFER_SIZE 1024

// Function to write data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

// Function to handle response from server
size_t handle_response(void *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *) userp;
    return fwrite(ptr, size, nmemb, file);
}

int main() {
    CURL *curl;
    CURLcode res;
    FILE *file;
    char url[100];

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    // Set URL to download
    strcpy(url, "https://example.com/file.txt");

    // Set up file to save response
    file = fopen("response.txt", "wb");

    // Set options for curl
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, handle_response);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

    // Perform the request
    res = curl_easy_perform(curl);

    // Check for errors
    if (res!= CURLE_OK) {
        fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
    } else {
        printf("Request completed successfully\n");
    }

    // Cleanup
    curl_easy_cleanup(curl);
    fclose(file);
    curl_global_cleanup();

    return 0;
}