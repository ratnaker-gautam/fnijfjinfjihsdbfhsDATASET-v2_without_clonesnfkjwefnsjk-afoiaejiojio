//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Callback function to sanitize the URL
size_t sanitize_url(char *ptr, size_t size, size_t nmemb, void *userdata)
{
    // Cast the userdata to a char pointer
    char *sanitized_url = (char *)userdata;

    // Initialize the sanitized URL
    strcpy(sanitized_url, "");

    // Parse the original URL and extract only the safe characters
    int i;
    char safe_chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=";
    for (i = 0; i < size * nmemb; i++)
    {
        if (strchr(safe_chars, ptr[i]) != NULL)
        {
            strncat(sanitized_url, &ptr[i], 1);
        }
    }

    // Return the size of the sanitized URL
    return strlen(sanitized_url);
}

int main(int argc, char *argv[])
{
    // Check if the URL is provided as an argument
    if (argc != 2)
    {
        printf("Usage: %s <URL>\n", argv[0]);
        return 0;
    }

    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_ALL);

    // Create a new CURL handle
    CURL *curl = curl_easy_init();

    // Set the URL to be sanitized
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the callback function to sanitize the URL
    char sanitized_url[2048];
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, sanitize_url);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, sanitized_url);

    // Perform the URL sanitization
    curl_easy_perform(curl);

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Cleanup the CURL handle and library
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}