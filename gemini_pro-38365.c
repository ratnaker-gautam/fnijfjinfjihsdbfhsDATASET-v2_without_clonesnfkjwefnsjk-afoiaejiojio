//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: rigorous
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define MAX_SANITIZED_URL_LENGTH (MAX_URL_LENGTH + 1)

struct curl_slist *scrub_url(const char *url)
{
    if (!url) {
        return NULL;
    }

    char *sanitized_url = malloc(MAX_SANITIZED_URL_LENGTH);
    if (!sanitized_url) {
        return NULL;
    }

    CURLU *url_parser = curl_url();
    if (!url_parser) {
        free(sanitized_url);
        return NULL;
    }

    CURLUcode error = curl_url_set(url_parser, CURLUPART_URL, url, CURLU_URLENCODE);
    if (error != CURLE_OK) {
        curl_url_cleanup(url_parser);
        free(sanitized_url);
        return NULL;
    }

    error = curl_url_get(url_parser, CURLUPART_URL, sanitized_url, MAX_SANITIZED_URL_LENGTH);
    if (error != CURLE_OK) {
        curl_url_cleanup(url_parser);
        free(sanitized_url);
        return NULL;
    }

    curl_url_cleanup(url_parser);

    // Escape the sanitized URL for use in a curl_slist
    char *escaped_sanitized_url = curl_easy_escape(NULL, sanitized_url, 0);
    free(sanitized_url);

    if (!escaped_sanitized_url) {
        return NULL;
    }

    struct curl_slist *headers = curl_slist_append(NULL, escaped_sanitized_url);
    curl_free(escaped_sanitized_url);

    return headers;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];

    struct curl_slist *headers = scrub_url(url);
    if (!headers) {
        printf("Error sanitizing URL: %s\n", url);
        return EXIT_FAILURE;
    }

    CURL *curl = curl_easy_init();
    if (!curl) {
        curl_slist_free_all(headers);
        printf("Error initializing curl\n");
        return EXIT_FAILURE;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    CURLcode error = curl_easy_perform(curl);
    if (error != CURLE_OK) {
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        printf("Error performing curl request: %s\n", curl_easy_strerror(error));
        return EXIT_FAILURE;
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    return EXIT_SUCCESS;
}