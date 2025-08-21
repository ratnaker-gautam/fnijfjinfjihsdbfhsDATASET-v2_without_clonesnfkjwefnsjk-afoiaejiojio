//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: satisfied
#include <curl/curl.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Custom URL sanitizer function
char *sanitize_url(char *url) {
    // Allocate memory for the sanitized URL
    char *sanitized_url = malloc(strlen(url) + 1);

    // Initialize the sanitized URL with the original URL
    strcpy(sanitized_url, url);

    // Replace all spaces with %20
    char *pos = strstr(sanitized_url, " ");
    while (pos != NULL) {
        *pos = '%';
        pos++;
        *pos = '2';
        pos++;
        *pos = '0';
        pos = strstr(pos, " ");
    }

    // Replace all non-alphanumeric characters with %XX
    for (int i = 0; i < strlen(sanitized_url); i++) {
        if (!isalnum(sanitized_url[i])) {
            sprintf(sanitized_url + i, "%%%02X", sanitized_url[i]);
            i += 2;
        }
    }

    // Return the sanitized URL
    return sanitized_url;
}

int main() {
    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_ALL);

    // Create a CURL handle
    CURL *curl = curl_easy_init();

    // Set the URL to fetch
    char *url = "http://example.com/path/with spaces";

    // Sanitize the URL
    char *sanitized_url = sanitize_url(url);

    // Set the sanitized URL as the CURLOPT_URL option
    curl_easy_setopt(curl, CURLOPT_URL, sanitized_url);

    // Perform the HTTP request
    CURLcode res = curl_easy_perform(curl);

    // Check if the HTTP request was successful
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
    } else {
        printf("HTTP request successful.\n");
    }

    // Cleanup the CURL handle and the CURL library
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    // Free the memory allocated for the sanitized URL
    free(sanitized_url);

    return 0;
}