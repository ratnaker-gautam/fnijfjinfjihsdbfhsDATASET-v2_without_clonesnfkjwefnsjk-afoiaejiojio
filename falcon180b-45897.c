//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to write data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Function to handle response data
size_t handle_response(void *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *)userp;
    return fwrite(ptr, size, nmemb, file);
}

int main(int argc, char *argv[]) {
    CURL *curl;
    FILE *file;
    CURLcode res;

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Create curl handle
    curl = curl_easy_init();

    // Set URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, "https://www.example.com");

    // Set write function
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, handle_response);

    // Set user data for write function
    file = fopen("response.txt", "w");
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

    // Perform the request
    res = curl_easy_perform(curl);

    // Check for errors
    if (res!= CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                curl_easy_strerror(res));
    }

    // Clean up
    curl_easy_cleanup(curl);
    fclose(file);

    // Shutdown curl
    curl_global_cleanup();

    return 0;
}