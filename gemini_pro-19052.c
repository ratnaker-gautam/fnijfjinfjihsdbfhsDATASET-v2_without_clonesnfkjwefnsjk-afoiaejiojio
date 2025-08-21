//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom callback function to sanitize URLs
size_t sanitize_url(void *ptr, size_t size, size_t nmemb, void *stream) {
    char *url = (char *)ptr;
    size_t len = size * nmemb;

    // Allocate memory for the sanitized URL
    char *sanitized_url = malloc(len + 1);
    if (sanitized_url == NULL) {
        return 0;
    }

    // Initialize the sanitized URL
    memset(sanitized_url, 0, len + 1);

    // Iterate over the URL and replace invalid characters
    for (size_t i = 0; i < len; i++) {
        char c = url[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '/' || c == ':' || c == '@' || c == '&' || c == '=' || c == '?' || c == '#' || c == '~') {
            sanitized_url[i] = c;
        } else {
            sanitized_url[i] = '%';
            sprintf(&sanitized_url[i + 1], "%02X", c);
            i += 2;
        }
    }

    // Copy the sanitized URL to the stream
    memcpy(stream, sanitized_url, len);

    // Free the allocated memory
    free(sanitized_url);

    // Return the length of the sanitized URL
    return len;
}

int main(void) {
    // Initialize the cURL library
    curl_global_init(CURL_GLOBAL_ALL);

    // Set up the cURL handle
    CURL *curl = curl_easy_init();
    if (curl == NULL) {
        fprintf(stderr, "Error: Unable to initialize cURL.\n");
        return EXIT_FAILURE;
    }

    // Set the URL to fetch
    char *url = "https://example.com/path/to/resource?query=string#fragment";

    // Set the URL sanitization callback
    curl_easy_setopt(curl, CURLOPT_URL, sanitize_url);

    // Set the write callback to capture the sanitized URL
    char *sanitized_url_buffer = malloc(strlen(url) + 1);
    if (sanitized_url_buffer == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for sanitized URL buffer.\n");
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }
    memset(sanitized_url_buffer, 0, strlen(url) + 1);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, sanitized_url_buffer);

    // Perform the URL fetch
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: Unable to fetch URL: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        free(sanitized_url_buffer);
        return EXIT_FAILURE;
    }

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url_buffer);

    // Cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    free(sanitized_url_buffer);

    return EXIT_SUCCESS;
}