//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "curl/curl.h"

// Our trusty magnifying glass
static size_t CurlSanitizedData(char *ptr, size_t size, size_t nmemb, void *userdata) {
    // Deduce the number of bytes Sherlock
    size_t bytes = size * nmemb;
    char *data = malloc(bytes + 1);
    if (!data) {
        return 0;
    }

    // Observe the raw data
    memcpy(data, ptr, bytes);
    data[bytes] = '\0';

    // Isolate the culprits
    char *needle = strstr(data, "%");
    while (needle) {
        // Replace with harmless entities
        *needle = '%';
        needle++;
        *needle = '2';
        needle++;
        *needle = '5';

        // Continue our investigation
        needle = strstr(needle, "%");
    }

    // Compose our findings
    memcpy(ptr, data, bytes);
    free(data);

    return bytes;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Elementary, my dear Watson! Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Prepare our toolkit
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Alas, I've hit a snag!\n");
        return EXIT_FAILURE;
    }

    // Set our target
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

    // Engage our sanitization protocol
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, CurlSanitizedData);

    // Commence our investigation
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "A setback, Watson! %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return EXIT_FAILURE;
    }

    curl_easy_cleanup(curl);
    return EXIT_SUCCESS;
}