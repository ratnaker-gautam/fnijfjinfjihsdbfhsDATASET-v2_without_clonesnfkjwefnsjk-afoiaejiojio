//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <stdbool.h>

// Callback function to sanitize the URL
size_t sanitize_callback(char *ptr, size_t size, size_t nmemb, void *userdata)
{
    // Get the URL
    char *url = (char *)userdata;

    // Check for invalid characters
    for (int i = 0; i < (size * nmemb); i++)
    {
        if (!isalnum(ptr[i]) && ptr[i] != '.' && ptr[i] != '_' && ptr[i] != '-' && ptr[i] != '~' && ptr[i] != '/')
        {
            ptr[i] = '_'; // Replace invalid character with an underscore
        }
    }

    // Return the sanitized URL
    return size * nmemb;
}

int main(int argc, char *argv[])
{
    // Check for the URL argument
    if (argc < 2)
    {
        printf("Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize libcurl
    curl_global_init(CURL_GLOBAL_ALL);

    // Create a new curl handle
    CURL *curl = curl_easy_init();

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the sanitize callback
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, sanitize_callback);

    // Set the user data (the URL)
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, argv[1]);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);

    // Check for errors
    if (res != CURLE_OK)
    {
        fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
        return EXIT_FAILURE;
    }

    // Get the sanitized URL
    char *sanitized_url = (char *)argv[1];

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return EXIT_SUCCESS;
}