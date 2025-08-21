//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Callback function to handle response data
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    char* data = (char*)malloc(realsize + 1);
    if (data == NULL) {
        printf("Error: Failed to allocate memory\n");
        return 0;
    }
    memcpy(data, contents, realsize);
    data[realsize] = '\0';
    printf("%s", data);
    free(data);
    return realsize;
}

int main() {
    CURL* curl;
    CURLcode res;

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Create curl handle
    curl = curl_easy_init();
    if (curl == NULL) {
        printf("Error: Failed to create curl handle\n");
        return 1;
    }

    // Set URL to fetch
    char* url = "http://example.com";

    // Set callback function
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    // Set verbose mode
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

    // Perform fetch
    res = curl_easy_perform(curl);
    if (res!= CURLE_OK) {
        printf("Error: Failed to fetch URL (%s)\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    // Cleanup curl
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}