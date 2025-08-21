//Falcon2-11B DATASET v1.0 Category: Building a HTTP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <curl/curl.h>
#include <string.h>

// Function to make an HTTP GET request
CURLcode make_request(const char* url, const char* method, const char* body) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *headers = NULL;

    // Initialize curl session
    curl = curl_easy_init();
    if (curl) {
        // Set request method
        headers = curl_slist_append(headers, "Content-Type: application/json");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        // Set request URL
        curl_easy_setopt(curl, CURLOPT_URL, url);

        // Set request method
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method);

        // Set request body
        if (body!= NULL) {
            curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body);
        }

        // Perform the request
        res = curl_easy_perform(curl);

        // Check for errors
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            return res;
        }

        // Cleanup
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }

    return res;
}

int main() {
    // HTTP GET request example
    const char* url = "https://api.example.com/data";
    const char* method = "GET";
    const char* body = "{\"query\": \"show me the data\"}";

    CURLcode res = make_request(url, method, body);
    if (res!= CURLE_OK) {
        fprintf(stderr, "Failed to make HTTP request: %s\n", curl_easy_strerror(res));
        return 1;
    }

    printf("HTTP request successful!\n");

    return 0;
}