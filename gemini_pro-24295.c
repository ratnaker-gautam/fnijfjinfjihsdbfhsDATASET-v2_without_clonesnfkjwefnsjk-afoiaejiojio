//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: satisfied
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom error handler to catch and handle errors from libcurl.
static int custom_error_handler(CURLcode code, const char *errstr)
{
    fprintf(stderr, "libcurl: %s (%d)", errstr, code);
    return 1;
}

// Custom URL sanitizer to remove unsafe characters from URLs.
static size_t custom_url_sanitizer(char *ptr, size_t size, size_t nmemb, void *stream)
{
    char *sanitized_url = calloc(size * nmemb + 1, sizeof(char));
    if (!sanitized_url)
    {
        return 0;
    }

    char *dst = sanitized_url;
    const char *src = ptr;

    while (*src)
    {
        if (isalnum(*src) || *src == '.' || *src == '/' || *src == ':' || *src == '_' || *src == '-' || *src == '~')
        {
            *dst++ = *src;
        }
        else
        {
            // Encode unsafe characters using percent-encoding.
            sprintf(dst, "%%%02X", *src);
            dst += 3;
        }

        src++;
    }

    *dst = '\0';

    // Replace the original URL with the sanitized version.
    memcpy(ptr, sanitized_url, size * nmemb);

    free(sanitized_url);

    return size * nmemb;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize libcurl with custom error and URL sanitizer handlers.
    curl_global_init(CURL_GLOBAL_ALL);
    curl_easy_setopt(NULL, CURLOPT_ERRORBUFFER, custom_error_handler);
    curl_easy_setopt(NULL, CURLOPT_URL, custom_url_sanitizer);

    // Create a new easy handle.
    CURL *curl = curl_easy_init();
    if (!curl)
    {
        fprintf(stderr, "Failed to initialize libcurl.\n");
        return EXIT_FAILURE;
    }

    // Set the URL to fetch.
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Set the write callback to write the response to stdout.
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, fwrite);

    // Perform the HTTP request.
    CURLcode res = curl_easy_perform(curl);

    // Check for errors.
    if (res != CURLE_OK)
    {
        fprintf(stderr, "Failed to fetch URL: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    // Clean up the easy handle.
    curl_easy_cleanup(curl);

    return EXIT_SUCCESS;
}