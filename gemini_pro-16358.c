//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to sanitize a URL
char *sanitize_url(char *url) {
    // Allocate memory for the sanitized URL
    char *sanitized_url = (char *)malloc(strlen(url) + 1);

    // Copy the URL to the sanitized URL
    strcpy(sanitized_url, url);

    // Replace any spaces with %20
    for (int i = 0; i < strlen(sanitized_url); i++) {
        if (sanitized_url[i] == ' ') {
            sanitized_url[i] = '%';
            sanitized_url[i + 1] = '2';
            sanitized_url[i + 2] = '0';
        }
    }

    // Return the sanitized URL
    return sanitized_url;
}

// Main function
int main() {
    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Create a CURL handle
    CURL *curl = curl_easy_init();

    // Set the URL to be sanitized
    char *url = "https://www.example.com/index.php?title=Main%20Page";

    // Sanitize the URL
    char *sanitized_url = sanitize_url(url);

    // Set the sanitized URL as the URL to be fetched
    curl_easy_setopt(curl, CURLOPT_URL, sanitized_url);

    // Perform the HTTP GET request
    CURLcode res = curl_easy_perform(curl);

    // Check for errors
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
        return EXIT_FAILURE;
    }

    // Get the HTTP response code
    long response_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Print the HTTP response code
    printf("HTTP response code: %ld\n", response_code);

    // Cleanup the CURL handle
    curl_easy_cleanup(curl);

    // Cleanup the CURL library
    curl_global_cleanup();

    // Free the sanitized URL
    free(sanitized_url);

    // Return success
    return EXIT_SUCCESS;
}