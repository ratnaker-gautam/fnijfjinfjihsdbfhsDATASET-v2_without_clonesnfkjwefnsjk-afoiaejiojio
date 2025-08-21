//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

#define MAX_URL_LENGTH 1000
#define BUFFER_SIZE 4096

// Function prototypes
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp);

int main() {
    CURL* curl;
    CURLcode res;
    char url[MAX_URL_LENGTH];
    struct curl_slist* headers = NULL;

    printf("Enter the URL to fetch: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    // Set up the CURL session
    curl = curl_easy_init();
    if (curl) {
        // Set the URL to fetch
        curl_easy_setopt(curl, CURLOPT_URL, url);

        // Set the callback function for writing the response data
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        // Set the user data for the callback function
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

        // Set any additional headers
        headers = curl_slist_append(headers, "User-Agent: My HTTP Client");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        // Perform the request
        res = curl_easy_perform(curl);

        // Check for errors
        if (res!= CURLE_OK) {
            fprintf(stderr, "CURL error: %s\n", curl_easy_strerror(res));
        }

        // Clean up the CURL session
        curl_easy_cleanup(curl);
    }

    return 0;
}

// Callback function for writing the response data
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    return fwrite(contents, size, nmemb, stdout);
}