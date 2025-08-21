//Code Llama-13B DATASET v1.0 Category: URL Sanitizer ; Style: safe
/*
 * A safe URL sanitizer program in C.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_URL_LEN 1024

bool is_valid_url(const char *url) {
    // Check if the URL is empty or not
    if (url == NULL || strlen(url) == 0) {
        return false;
    }

    // Check if the URL contains only valid characters
    for (int i = 0; i < strlen(url); i++) {
        if (!isalnum(url[i]) && url[i] != '-' && url[i] != '_' && url[i] != '.') {
            return false;
        }
    }

    return true;
}

char *sanitize_url(const char *url) {
    // Check if the URL is valid
    if (!is_valid_url(url)) {
        return NULL;
    }

    // Allocate memory for the sanitized URL
    char *sanitized_url = malloc(MAX_URL_LEN);
    if (sanitized_url == NULL) {
        return NULL;
    }

    // Copy the URL to the sanitized URL
    strcpy(sanitized_url, url);

    // Replace any non-alphanumeric characters with underscores
    for (int i = 0; i < strlen(sanitized_url); i++) {
        if (!isalnum(sanitized_url[i])) {
            sanitized_url[i] = '_';
        }
    }

    return sanitized_url;
}

int main() {
    char url[] = "https://www.example.com/path/to/file.html?query=param";
    char *sanitized_url = sanitize_url(url);
    printf("Sanitized URL: %s\n", sanitized_url);
    return 0;
}