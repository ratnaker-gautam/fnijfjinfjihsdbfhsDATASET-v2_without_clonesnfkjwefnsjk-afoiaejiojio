//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to write data to file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

// Function to handle response data
size_t handle_response(void *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *) userp;
    size_t written = fwrite(ptr, size, nmemb, file);
    return written;
}

int main() {
    // Initialize cURL
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if (curl) {
        // Set URL to fetch
        char url[100] = "https://jsonplaceholder.typicode.com/posts";

        // Set filename to save response
        char filename[100] = "response.txt";

        // Open file for writing
        FILE *file = fopen(filename, "wb");
        if (!file) {
            printf("Failed to open file for writing\n");
            exit(1);
        }

        // Set callback functions
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        // Perform request
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            printf("Request failed: %s\n", curl_easy_strerror(res));
        }

        // Close file
        fclose(file);

        // Cleanup cURL
        curl_easy_cleanup(curl);
    }

    return 0;
}