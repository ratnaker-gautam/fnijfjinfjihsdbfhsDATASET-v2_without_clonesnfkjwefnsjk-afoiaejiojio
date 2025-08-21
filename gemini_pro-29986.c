//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: secure
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <curl/curl.h>

// Custom callback function to sanitize URLs
size_t sanitize_url(char *buffer, size_t size, size_t nmemb, void *userp)
{
    char *sanitized_url = malloc(size * nmemb + 1);
    if (!sanitized_url) {
        return 0;  // Error allocating memory
    }

    // Replace any unsafe characters with underscores
    for (char *ptr = buffer; *ptr; ptr++) {
        if (!isalnum(*ptr) && *ptr != '.' && *ptr != '-' && *ptr != '_') {
            *ptr = '_';
        }
    }

    memcpy(sanitized_url, buffer, size * nmemb);
    sanitized_url[size * nmemb] = '\0';

    // Pass the sanitized URL to the user data
    *((char **)userp) = sanitized_url;

    // Return the size of the sanitized URL
    return size * nmemb;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize CURL
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error initializing CURL\n");
        return EXIT_FAILURE;
    }

    // Set the URL to retrieve
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the callback function to sanitize the URL
    char *sanitized_url = NULL;
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, sanitize_url);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &sanitized_url);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Error retrieving URL: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        free(sanitized_url);
        return EXIT_FAILURE;
    }

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Cleanup CURL
    curl_easy_cleanup(curl);
    free(sanitized_url);

    return EXIT_SUCCESS;
}