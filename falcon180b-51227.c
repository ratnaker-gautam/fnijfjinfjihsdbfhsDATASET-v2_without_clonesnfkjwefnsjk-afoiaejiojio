//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Callback function to handle response data
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    char* data = (char*) contents;

    // Write response data to stdout
    fwrite(data, realsize, 1, stdout);

    return realsize;
}

// Function to perform HTTP GET request
int PerformHttpGet(char* url) {
    CURL* curl;
    CURLcode res;

    // Initialize curl session
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Create curl handle
    curl = curl_easy_init();

    // Set URL to retrieve
    curl_easy_setopt(curl, CURLOPT_URL, url);

    // Set callback function to handle response data
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    // Perform HTTP GET request
    res = curl_easy_perform(curl);

    // Cleanup curl session
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    // Return HTTP status code
    return res;
}

// Main function
int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    // Perform HTTP GET request and print response data
    int status = PerformHttpGet(argv[1]);

    if (status!= CURLE_OK) {
        printf("HTTP GET request failed: %s\n", curl_easy_strerror(status));
        return 1;
    }

    return 0;
}