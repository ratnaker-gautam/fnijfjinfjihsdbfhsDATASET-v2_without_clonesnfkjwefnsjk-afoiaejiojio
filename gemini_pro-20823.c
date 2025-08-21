//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom CURL sanitization callback function
size_t sanitize_callback(char *ptr, size_t size, size_t nmemb, void *userdata)
{
    // Get the original URL from userdata
    char *original_url = (char *)userdata;

    // Sanitize the URL by removing any unsafe characters
    char *sanitized_url = curl_easy_escape(NULL, original_url, 0);

    // Check if sanitization was successful
    if (!sanitized_url) {
        fprintf(stderr, "Error: Failed to sanitize URL '%s'\n", original_url);
        return 0;
    }

    // Copy the sanitized URL to the output buffer
    size_t sanitized_len = strlen(sanitized_url);
    memcpy(ptr, sanitized_url, sanitized_len);

    // Free the sanitized URL
    curl_free(sanitized_url);

    // Return the number of bytes written
    return sanitized_len;
}

int main(int argc, char *argv[])
{
    // Check if an argument was provided
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize CURL
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error: Failed to initialize CURL\n");
        return EXIT_FAILURE;
    }

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the sanitization callback function
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)argv[1]);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, sanitize_callback);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: Failed to fetch URL '%s': %s\n", argv[1], curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    // Cleanup CURL
    curl_easy_cleanup(curl);

    return EXIT_SUCCESS;
}