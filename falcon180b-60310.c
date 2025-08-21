//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to write data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

// Function to handle response data
size_t handle_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *)userp;
    size_t written = fwrite(ptr, size, nmemb, file);
    return written;
}

int main() {
    CURL *curl;
    CURLcode res;
    FILE *file;

    // Initialize the curl session
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    // Set the URL to fetch
    char url[] = "http://example.com";

    // Set the file to write the response to
    file = fopen("response.txt", "wb");

    // Set the callback functions
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, handle_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

    // Fetch the URL
    res = curl_easy_perform(curl);

    // Check for errors
    if(res!= CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                curl_easy_strerror(res));
    }

    // Clean up the curl session
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    // Close the file
    fclose(file);

    return 0;
}