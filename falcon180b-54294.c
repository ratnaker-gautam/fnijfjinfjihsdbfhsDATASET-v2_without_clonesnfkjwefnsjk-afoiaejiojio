//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

/* Function to check if a character is a valid URL character */
static bool is_valid_url_char(char c) {
    if (isalnum(c)) {
        return true;
    }
    switch (c) {
        case '-':
        case '_':
        case '.':
        case '~':
            return true;
        default:
            return false;
    }
}

/* Function to sanitize a URL */
char* sanitize_url(const char* url) {
    char* sanitized_url = malloc(MAX_URL_LENGTH * sizeof(char));
    if (sanitized_url == NULL) {
        printf("Error: Could not allocate memory for sanitized URL.\n");
        exit(1);
    }
    memset(sanitized_url, 0, MAX_URL_LENGTH);

    int sanitized_url_length = 0;
    int i = 0;
    while (url[i]!= '\0') {
        if (is_valid_url_char(url[i])) {
            sanitized_url[sanitized_url_length++] = url[i];
        }
        i++;
    }
    sanitized_url[sanitized_url_length] = '\0';

    return sanitized_url;
}

int main() {
    char* url = "https://example.com/path/to/resource?query=string#fragment";
    char* sanitized_url = sanitize_url(url);
    printf("Sanitized URL: %s\n", sanitized_url);
    free(sanitized_url);
    return 0;
}