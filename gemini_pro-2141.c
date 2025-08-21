//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Define the URL we want to fetch
const char* url = "https://example.com";

// Define the callback function to handle the HTTP response
size_t write_callback(void *buffer, size_t size, size_t nmemb, void *userp) {
    // Cast the user pointer to a FILE pointer
    FILE *fp = (FILE*)userp;

    // Write the data to the file
    fwrite(buffer, size, nmemb, fp);

    // Return the number of bytes written
    return size * nmemb;
}

int main() {
    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_ALL);

    // Create a CURL handle
    CURL *curl = curl_easy_init();

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, url);

    // Set the callback function to handle the HTTP response
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

    // Open a file to save the response to
    FILE *fp = fopen("response.html", "wb");

    // Set the file pointer as the user pointer
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

    // Perform the HTTP request
    curl_easy_perform(curl);

    // Close the file
    fclose(fp);

    // Cleanup the CURL handle
    curl_easy_cleanup(curl);

    // Cleanup the CURL library
    curl_global_cleanup();

    return 0;
}