//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

// Callback function to sanitize the URL
size_t sanitize_url(void *buffer, size_t size, size_t nmemb, void *userp)
{
    char *sanitized_url = (char *)userp;

    // Get the original URL
    char *original_url = (char *)buffer;

    // Initialize the sanitized URL
    *sanitized_url = '\0';

    // Loop through the characters of the original URL
    for (int i = 0; i < strlen(original_url); i++)
    {
        char c = original_url[i];

        // Check if the character is allowed in a URL
        if (isalnum(c) || c == '+' || c == '/' || c == '.' || c == '-' || c == '_' || c == '~')
        {
            // Append the character to the sanitized URL
            strncat(sanitized_url, &c, 1);
        }
        else
        {
            // Replace the character with an escape sequence
            char escaped_character[4];
            snprintf(escaped_character, sizeof(escaped_character), "%%%02X", c);
            strcat(sanitized_url, escaped_character);
        }
    }

    // Return the length of the sanitized URL
    return strlen(sanitized_url);
}

int main(int argc, char **argv)
{
    // Check if the URL was provided as a command-line argument
    if (argc != 2)
    {
        printf("Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_ALL);

    // Create a new CURL handle
    CURL *handle = curl_easy_init();

    // Set the URL to be fetched
    curl_easy_setopt(handle, CURLOPT_URL, argv[1]);

    // Create a buffer to store the sanitized URL
    char sanitized_url[2048];

    // Set the callback function to sanitize the URL
    curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, sanitize_url);

    // Set the user data to the sanitized URL buffer
    curl_easy_setopt(handle, CURLOPT_WRITEDATA, sanitized_url);

    // Perform the HTTP request
    CURLcode res = curl_easy_perform(handle);

    // Check if the request was successful
    if (res != CURLE_OK)
    {
        printf("Error fetching URL: %s\n", curl_easy_strerror(res));
        return EXIT_FAILURE;
    }

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Cleanup the CURL handle and library
    curl_easy_cleanup(handle);
    curl_global_cleanup();

    return EXIT_SUCCESS;
}