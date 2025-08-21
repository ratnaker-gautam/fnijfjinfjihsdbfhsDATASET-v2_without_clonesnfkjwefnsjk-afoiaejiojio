//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to write response data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Function to handle response data
size_t handle_response(void *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *) userp;
    return fwrite(ptr, size, nmemb, file);
}

int main() {
    CURL *curl;
    FILE *file;
    CURLcode res;

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    // Set the URL to fetch
    char url[] = "https://www.example.com";

    // Set the file to write the response to
    file = fopen("response.txt", "wb");

    // Set the write function callback
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, handle_response);

    // Set the write function user data
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, url);

    // Fetch the URL
    res = curl_easy_perform(curl);

    // Check for errors
    if (res!= CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                curl_easy_strerror(res));
    }

    // Clean up
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    fclose(file);

    return 0;
}