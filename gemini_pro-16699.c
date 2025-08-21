//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: sophisticated
#include <curl/curl.h>
#include <string.h>
#include <stdlib.h>

// Custom callback function to sanitize URLs
static size_t sanitize_url_callback(void *contents, size_t size, size_t nmemb, void *userp)
{
    char *url = (char *)contents;
    size_t url_len = size * nmemb;

    // Check if the URL contains any dangerous characters
    const char *dangerous_chars = "<>&\"'";
    for (size_t i = 0; i < url_len; i++)
    {
        if (strchr(dangerous_chars, url[i]) != NULL)
        {
            // Replace the dangerous character with a safe character
            url[i] = '_';
        }
    }

    // Return the sanitized URL
    return url_len;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize the cURL library
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Create a new cURL handle
    CURL *curl = curl_easy_init();
    if (curl == NULL)
    {
        fprintf(stderr, "Error initializing cURL\n");
        curl_global_cleanup();
        return EXIT_FAILURE;
    }

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the custom callback function to sanitize the URL
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, sanitize_url_callback);

    // Perform the HTTP request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK)
    {
        fprintf(stderr, "Error performing HTTP request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return EXIT_FAILURE;
    }

    // Get the sanitized URL from the response
    char *sanitized_url;
    curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL, &sanitized_url);

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Cleanup the cURL handle
    curl_easy_cleanup(curl);

    // Cleanup the cURL library
    curl_global_cleanup();

    return EXIT_SUCCESS;
}