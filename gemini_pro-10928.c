//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: lively
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Callback function to validate and sanitize URLs passed through libcurl
size_t filter_url_callback(char *buffer, size_t size, size_t nitems, void *userdata)
{
    size_t total_bytes = size * nitems;
    char *sanitized_buffer = malloc(total_bytes + 1);
    if (!sanitized_buffer)
    {
        return 0; // Memory allocation error
    }

    int sanitized_index = 0;
    for (int i = 0; i < total_bytes; i++)
    {
        char current_char = buffer[i];
        // Strip any special characters or invalid URL characters
        if (isalnum(current_char) || current_char == '.' || current_char == '/' || current_char == '?' || current_char == '=')
        {
            sanitized_buffer[sanitized_index++] = current_char;
        }
    }

    sanitized_buffer[sanitized_index] = '\0'; // Terminate the sanitized string
    strcpy(buffer, sanitized_buffer); // Replace the original buffer with the sanitized version
    free(sanitized_buffer);        // Free the temporary buffer
    return total_bytes;   // Return the number of bytes received
}

int main(int argc, char *argv[])
{
    // Initialize the libcurl environment
    CURL *curl = curl_easy_init();
    if (!curl)
    {
        fprintf(stderr, "Error initializing libcurl!\n");
        return EXIT_FAILURE;
    }

    // Set up the URL and the callback function
    char *input_url = argv[1];
    if (!input_url)
    {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    curl_easy_setopt(curl, CURLOPT_URL, input_url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, filter_url_callback);

    // Execute the sanitized URL request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK)
    {
        fprintf(stderr, "Error performing URL request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    // Clean up the curl environment
    curl_easy_cleanup(curl);

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", input_url);

    return EXIT_SUCCESS;
}