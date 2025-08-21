//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Callback function to handle received data
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    char *data = (char*)malloc(realsize + 1);
    if (data == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return 0;
    }
    memcpy(data, contents, realsize);
    data[realsize] = '\0';
    printf("%s", data);
    free(data);
    return realsize;
}

// Main function to send HTTP request and handle response
int main() {
    CURL *curl;
    CURLcode res;

    // Initialize curl session
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl == NULL) {
        fprintf(stderr, "Failed to initialize curl\n");
        return 1;
    }

    // Set URL to send request to
    char url[] = "https://jsonplaceholder.typicode.com/posts";

    // Set callback function to handle received data
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    // Set HTTP method to GET
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET");

    // Execute request and check for errors
    res = curl_easy_perform(curl);
    if (res!= CURLE_OK) {
        fprintf(stderr, "Failed to send request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    // Cleanup curl session
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}