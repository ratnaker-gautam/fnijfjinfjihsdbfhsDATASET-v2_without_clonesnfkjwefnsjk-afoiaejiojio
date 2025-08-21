//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to write the response data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Function to handle response data
size_t handle_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *)userp;
    size_t written = fwrite(ptr, size, nmemb, file);
    return written;
}

int main(int argc, char *argv[]) {
    CURL *curl;
    CURLcode res;
    FILE *file;
    char url[100];

    // Initialize the curl session
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    // Set the URL to fetch
    strcpy(url, "https://www.example.com");

    // Open a file to store the response data
    file = fopen("response.txt", "wb");

    // Set the write function callback
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, handle_data);

    // Set the user data for the write function callback
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, url);

    // Fetch the URL and store the response data in the file
    res = curl_easy_perform(curl);

    // Check for any errors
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