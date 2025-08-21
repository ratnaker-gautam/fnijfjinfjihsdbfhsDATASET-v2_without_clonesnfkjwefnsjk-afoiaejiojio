//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: inquisitive
// Embark on an Uptime Monitoring Adventure!

#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

// A curious HTTP response receiver
size_t receive_response(char *ptr, size_t size, size_t nmemb, void *userdata) {
    // Calculate the size of the received data
    size_t received = size * nmemb;

    // Inspect the response code
    long response_code;
    CURLcode curl_code = curl_easy_getinfo(userdata, CURLINFO_RESPONSE_CODE, &response_code);
    if (curl_code != CURLE_OK) {
        fprintf(stderr, "Failed to retrieve response code: %s\n", curl_easy_strerror(curl_code));
        return received;
    }

    // Report the findings
    printf("Response Code: %ld\n", response_code);

    return received;
}

int main() {
    // Initialize the CURL library
    CURL *curl = curl_easy_init();

    // Compose the URL of our target website
    char *target_url = "https://example.com";

    // Set the URL for our request
    curl_easy_setopt(curl, CURLOPT_URL, target_url);

    // Configure the response receiver
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, receive_response);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, curl);

    // Perform the request
    CURLcode curl_code = curl_easy_perform(curl);
    if (curl_code != CURLE_OK) {
        fprintf(stderr, "Failed to perform request: %s\n", curl_easy_strerror(curl_code));
        return EXIT_FAILURE;
    }

    // Cleanup the CURL library
    curl_easy_cleanup(curl);

    // Conclude the monitoring session
    printf("Uptime monitoring complete!\n");

    return EXIT_SUCCESS;
}