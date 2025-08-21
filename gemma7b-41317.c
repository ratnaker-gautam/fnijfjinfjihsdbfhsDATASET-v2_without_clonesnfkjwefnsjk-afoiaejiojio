//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: expert-level
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_URL_LEN 255

int main() {

    char url[MAX_URL_LEN];

    printf("Enter a URL: ");
    fgets(url, MAX_URL_LEN, stdin);

    // Normalize the URL
    char normalized_url[MAX_URL_LEN];
    normalize_url(url, normalized_url);

    // Print the normalized URL
    printf("Normalized URL: %s\n", normalized_url);

    return 0;
}

void normalize_url(char *url, char *normalized_url) {
    char *p = url;
    char *q = normalized_url;

    // Convert the URL to lowercase
    while (*p) {
        *q = tolower(*p);
        p++;
        q++;
    }

    // Remove invalid characters
    p = normalized_url;
    q = normalized_url;
    while (*p) {
        if (!isalnum(*p) && *p != '-' && *p != '_') {
            *q = NULL;
            p++;
        } else {
            q++;
            p++;
        }
    }

    // Remove unnecessary delimiters
    p = normalized_url;
    q = normalized_url;
    while (*p) {
        if (*p == '/' && *(p-1) == '/') {
            p--;
        } else {
            q++;
            p++;
        }
    }

    // Copy the normalized URL to the output buffer
    strcpy(normalized_url, q);
}