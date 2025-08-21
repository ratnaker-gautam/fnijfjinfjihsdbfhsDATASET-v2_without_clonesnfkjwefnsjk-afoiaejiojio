//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: synchronous
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom callback function to sanitize URLs
size_t sanitize_url_callback(void *ptr, size_t size, size_t nmemb, void *stream) {
    char *buffer = (char *)ptr;
    size_t total_size = size * nmemb;

    // Iterate over the URL and check for unsafe characters
    for (size_t i = 0; i < total_size; i++) {
        char c = buffer[i];

        // Replace unsafe characters with their percent-encoded equivalents
        switch (c) {
            case '<':
                buffer[i] = '%';
                buffer[i + 1] = '3';
                buffer[i + 2] = 'C';
                i += 2;
                break;
            case '>':
                buffer[i] = '%';
                buffer[i + 1] = '3';
                buffer[i + 2] = 'E';
                i += 2;
                break;
            case '"':
                buffer[i] = '%';
                buffer[i + 1] = '2';
                buffer[i + 2] = '2';
                i += 2;
                break;
            case '\'':
                buffer[i] = '%';
                buffer[i + 1] = '2';
                buffer[i + 2] = '7';
                i += 2;
                break;
            case '#':
                buffer[i] = '%';
                buffer[i + 1] = '2';
                buffer[i + 2] = '3';
                i += 2;
                break;
            case '%':
                buffer[i] = '%';
                buffer[i + 1] = '2';
                buffer[i + 2] = '5';
                i += 2;
                break;
        }
    }

    // Return the modified buffer size
    return total_size;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Create a new CURL handle
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Failed to initialize cURL\n");
        return EXIT_FAILURE;
    }

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the callback function for URL sanitization
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, sanitize_url_callback);

    // Send the HTTP request and wait for response
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Failed to fetch URL: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    // Retrieve the sanitized URL
    char *sanitized_url;
    res = curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL, &sanitized_url);
    if (res != CURLE_OK) {
        fprintf(stderr, "Failed to retrieve sanitized URL: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Cleanup the CURL handle
    curl_easy_cleanup(curl);

    // Cleanup the CURL library
    curl_global_cleanup();

    return EXIT_SUCCESS;
}