//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom URL sanitizer function
char *sanitize_url(char *url) {
    // Create a new buffer for the sanitized URL
    char *sanitized_url = malloc(strlen(url) + 1);
    if (!sanitized_url) {
        return NULL;
    }

    // Copy the original URL into the sanitized buffer
    strcpy(sanitized_url, url);

    // Replace all unsafe characters with their escaped equivalents
    for (char *p = sanitized_url; *p != '\0'; p++) {
        switch (*p) {
            case ' ':
                *p = '+';
                break;
            case '\'':
            case '"':
            case '<':
            case '>':
            case '#':
            case '%':
            case '{':
            case '}':
            case '|':
            case '\\':
            case '^':
            case '~':
            case '`':
                *p = '%';
                p++;
                sprintf(p, "%02hhX", *p);
                p++;
                break;
        }
    }

    // Return the sanitized URL
    return sanitized_url;
}

int main(void) {
    // Set up the CURL session
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Failed to initialize CURL\n");
        return EXIT_FAILURE;
    }

    // Set the URL to fetch
    char *url = "https://example.com/search?q=%27malicious%20input%27";

    // Sanitize the URL
    char *sanitized_url = sanitize_url(url);
    if (!sanitized_url) {
        fprintf(stderr, "Failed to sanitize URL\n");
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    // Set the sanitized URL as the target
    curl_easy_setopt(curl, CURLOPT_URL, sanitized_url);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Failed to fetch URL: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        free(sanitized_url);
        return EXIT_FAILURE;
    }

    // Clean up
    curl_easy_cleanup(curl);
    free(sanitized_url);

    return EXIT_SUCCESS;
}